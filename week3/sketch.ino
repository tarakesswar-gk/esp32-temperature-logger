
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "DHT.h"

// ---------------- WIFI SETTINGS ----------------

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ---------------- THINGSPEAK SETTINGS ----------------

unsigned long CHANNEL_ID = 3627713;
const char* WRITE_API_KEY = "QH5RDR0G46FN5QAZ";

// ---------------- SENSOR SETTINGS ----------------

#define DHT_PIN 15
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// ---------------- TIMING ----------------

const unsigned long UPLOAD_INTERVAL = 20000;

unsigned long previousUpload = 0;

// ---------------- SERVER ----------------

const char* SERVER_URL =
  "https://api.thingspeak.com/update";

// ---------------- WIFI CONNECTION ----------------

void connectWiFi() {

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(250);
    Serial.print(".");
    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected successfully!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection failed.");
  }
}

// ---------------- SEND DATA ----------------

void uploadData(float temperature, float humidity) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    connectWiFi();
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Upload cancelled: WiFi unavailable.");
    return;
  }

  WiFiClientSecure secureClient;
  secureClient.setInsecure();

  HTTPClient http;

  if (!http.begin(secureClient, SERVER_URL)) {
    Serial.println("HTTP initialization failed.");
    return;
  }

  http.addHeader(
    "Content-Type",
    "application/x-www-form-urlencoded"
  );

  String postData = "api_key=" + String(WRITE_API_KEY);
  postData += "&field1=" + String(temperature, 2);
  postData += "&field2=" + String(humidity, 2);

  Serial.println("Uploading data to ThingSpeak...");

  int responseCode = http.POST(postData);

  if (responseCode > 0) {

    String response = http.getString();

    Serial.print("HTTP Response Code: ");
    Serial.println(responseCode);

    Serial.print("ThingSpeak Entry ID: ");
    Serial.println(response);

    if (response.toInt() > 0) {
      Serial.println("Data uploaded successfully!");
    } else {
      Serial.println("Upload rejected. Check API key and rate limit.");
    }

  } else {

    Serial.print("HTTP Error: ");
    Serial.println(http.errorToString(responseCode));

  }

  http.end();
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println(" ESP32 TEMPERATURE LOGGER");
  Serial.println(" ALTRION - WEEK 3");
  Serial.println("================================");

  dht.begin();

  connectWiFi();

  Serial.println();
  Serial.println("System ready!");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  if (millis() - previousUpload >= UPLOAD_INTERVAL ||
      previousUpload == 0) {

    previousUpload = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {

      Serial.println("DHT22 sensor reading failed!");
      return;

    }

    Serial.println();
    Serial.println("-------- SENSOR READINGS --------");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.println("---------------------------------");

    uploadData(temperature, humidity);

    Serial.println("Next upload in 20 seconds.");

  }

  delay(100);
}
