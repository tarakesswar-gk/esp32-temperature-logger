
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include <FS.h>
#include <LittleFS.h>
#include "esp_sleep.h"
#include "esp_attr.h"

// ==================================================
// 1. WIFI SETTINGS
// ==================================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ==================================================
// 2. THINGSPEAK SETTINGS
// ==================================================

// Generate a NEW Write API Key and paste it here.
// Do not reuse the exposed key from your uploaded file.

const char* WRITE_API_KEY = "YJ5V8M93VWCUK1ND";

const char* SERVER_URL =
  "https://api.thingspeak.com/update";

// ==================================================
// 3. SENSOR SETTINGS
// ==================================================

#define DHT_PIN 15
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// ==================================================
// 4. PROJECT SETTINGS
// ==================================================

#define BUFFER_SIZE 5

// 1 = Wokwi software sleep simulation
// 0 = Actual ESP32 deep sleep on physical hardware

#define SIMULATE_SLEEP 1

const uint32_t SLEEP_SECONDS = 10;

const uint64_t SLEEP_INTERVAL_MS =
  (uint64_t)SLEEP_SECONDS * 1000ULL;

const uint32_t UPLOAD_EVERY_CYCLES = 2;

// ==================================================
// 5. RTC MEMORY VARIABLES
// ==================================================

RTC_DATA_ATTR uint32_t wakeCount = 0;

RTC_DATA_ATTR float temperatureBuffer[BUFFER_SIZE] = {0};

RTC_DATA_ATTR float humidityBuffer[BUFFER_SIZE] = {0};

RTC_DATA_ATTR uint64_t timeBuffer[BUFFER_SIZE] = {0};

RTC_DATA_ATTR int writeIndex = 0;

RTC_DATA_ATTR int readingsStored = 0;

RTC_DATA_ATTR uint64_t elapsedSleepMs = 0;

// ==================================================
// 6. GLOBAL VARIABLES
// ==================================================

bool filesystemReady = false;

const char* LOG_FILE = "/temperature_log.csv";

// ==================================================
// 7. INITIALIZE LITTLEFS
// ==================================================

void initializeStorage() {

  Serial.println("\nInitializing LittleFS...");

  // First try mounting the existing filesystem.
  if (!LittleFS.begin(false)) {

    Serial.println("LittleFS mount failed.");

    Serial.println("Attempting filesystem format...");

    // Format only when mounting fails.
    if (!LittleFS.format()) {

      Serial.println("LittleFS formatting failed!");

      filesystemReady = false;

      return;
    }

    Serial.println("LittleFS formatted successfully.");

    // Try mounting again after formatting.
    if (!LittleFS.begin(false)) {

      Serial.println("LittleFS mount failed after formatting!");

      filesystemReady = false;

      return;
    }
  }

  filesystemReady = true;

  Serial.println("LittleFS initialized successfully!");

  // Create CSV file if it does not exist.
  if (!LittleFS.exists(LOG_FILE)) {

    File file = LittleFS.open(LOG_FILE, "w");

    if (file) {

      file.println(
        "WakeCount,Timestamp_ms,Temperature_C,Humidity_percent"
      );

      file.close();

      Serial.println("CSV file created successfully.");

    } else {

      Serial.println("Could not create CSV file!");
    }
  } else {

    Serial.println("Existing CSV file found.");
  }
}

// ==================================================
// 8. RING BUFFER
// ==================================================

void storeReading(
  float temperature,
  float humidity,
  uint64_t timestamp
) {

  temperatureBuffer[writeIndex] = temperature;

  humidityBuffer[writeIndex] = humidity;

  timeBuffer[writeIndex] = timestamp;

  writeIndex = (writeIndex + 1) % BUFFER_SIZE;

  if (readingsStored < BUFFER_SIZE) {

    readingsStored++;
  }
}

// --------------------------------------------------

void displayBuffer() {

  Serial.println("\n----- RING BUFFER -----");

  int startIndex =
    (writeIndex - readingsStored + BUFFER_SIZE)
    % BUFFER_SIZE;

  for (int i = 0; i < readingsStored; i++) {

    int index = (startIndex + i) % BUFFER_SIZE;

    Serial.printf("\nEntry %d\n", i + 1);

    Serial.printf(
      "Temperature: %.2f C\n",
      temperatureBuffer[index]
    );

    Serial.printf(
      "Humidity: %.2f %%\n",
      humidityBuffer[index]
    );

    Serial.printf(
      "Timestamp: %llu ms\n",
      (unsigned long long)timeBuffer[index]
    );
  }

  Serial.println("-----------------------");
}

// ==================================================
// 9. SAVE DATA TO LITTLEFS
// ==================================================

void saveReadingToFlash(
  float temperature,
  float humidity,
  uint64_t timestamp
) {

  if (!filesystemReady) {

    Serial.println("LittleFS unavailable. Cannot save.");

    return;
  }

  File file = LittleFS.open(LOG_FILE, "a");

  if (!file) {

    Serial.println("Could not open CSV file!");

    return;
  }

  file.printf(
    "%lu,%llu,%.2f,%.2f\n",
    (unsigned long)wakeCount,
    (unsigned long long)timestamp,
    temperature,
    humidity
  );

  file.close();

  Serial.println("Reading successfully saved to LittleFS.");
}

// ==================================================
// 10. WIFI CONNECTION
// ==================================================

bool connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {

    return true;
  }

  Serial.println("\nConnecting to WiFi...");

  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  int attempts = 0;

  while (
    WiFi.status() != WL_CONNECTED &&
    attempts < 40
  ) {

    delay(250);

    Serial.print(".");

    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi connected successfully!");

    Serial.print("IP Address: ");

    Serial.println(WiFi.localIP());

    return true;

  } else {

    Serial.println("WiFi connection failed!");

    return false;
  }
}

// ==================================================
// 11. THINGSPEAK CLOUD UPLOAD
// ==================================================

void uploadData(
  float temperature,
  float humidity
) {

  Serial.println("\nUploading to ThingSpeak...");

  if (
    String(WRITE_API_KEY) ==
    "PASTE_YOUR_NEW_WRITE_API_KEY"
  ) {

    Serial.println(
      "Please enter your new ThingSpeak Write API Key."
    );

    return;
  }

  if (!connectWiFi()) {

    Serial.println("Upload cancelled: WiFi unavailable.");

    return;
  }

  WiFiClientSecure secureClient;

  // Educational Wokwi demonstration only.
  // Production hardware should verify the server certificate.

  secureClient.setInsecure();

  HTTPClient http;

  if (!http.begin(secureClient, SERVER_URL)) {

    Serial.println("HTTP initialization failed!");

    return;
  }

  http.addHeader(
    "Content-Type",
    "application/x-www-form-urlencoded"
  );

  String postData =
    "api_key=" + String(WRITE_API_KEY);

  postData += "&field1=" + String(temperature, 2);

  postData += "&field2=" + String(humidity, 2);

  int responseCode = http.POST(postData);

  if (responseCode > 0) {

    String response = http.getString();

    Serial.print("HTTP Response Code: ");

    Serial.println(responseCode);

    Serial.print("ThingSpeak Entry ID: ");

    Serial.println(response);

    if (response.toInt() > 0) {

      Serial.println("Cloud upload successful!");

    } else {

      Serial.println(
        "Upload rejected. Check API key or rate limit."
      );
    }

  } else {

    Serial.print("HTTP Error: ");

    Serial.println(http.errorToString(responseCode));
  }

  http.end();
}

// ==================================================
// 12. SENSOR READING
// ==================================================

void readSensor() {

  float temperature = dht.readTemperature();

  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT22 reading failed!");

    return;
  }

#if SIMULATE_SLEEP

  uint64_t timestamp = millis();

#else

  uint64_t timestamp = elapsedSleepMs + millis();

#endif

  Serial.println("\n----- SENSOR READINGS -----");

  Serial.printf(
    "Temperature: %.2f C\n",
    temperature
  );

  Serial.printf(
    "Humidity: %.2f %%\n",
    humidity
  );

  Serial.printf(
    "Timestamp: %llu ms\n",
    (unsigned long long)timestamp
  );

  // Store reading in ring buffer.

  storeReading(
    temperature,
    humidity,
    timestamp
  );

  // Display latest five readings.

  displayBuffer();

  // Save reading to flash.

  saveReadingToFlash(
    temperature,
    humidity,
    timestamp
  );

  // Upload every second measurement cycle.

  if (wakeCount % UPLOAD_EVERY_CYCLES == 0) {

    uploadData(
      temperature,
      humidity
    );

  } else {

    Serial.println(
      "Cloud upload skipped this cycle."
    );
  }
}

// ==================================================
// 13. SLEEP MANAGEMENT
// ==================================================

void enterSleep() {

  Serial.println("\n----- LOW POWER MODE -----");

#if SIMULATE_SLEEP

  Serial.println("Mode: Wokwi software simulation.");

  Serial.println("Simulated sleep duration: 10 seconds.");

  Serial.flush();

  // Software delay only. Not actual deep sleep.

  delay(SLEEP_INTERVAL_MS);

  Serial.println("Simulated sleep interval completed!");

#else

  Serial.println("Mode: Actual ESP32 deep sleep.");

  elapsedSleepMs += millis() + SLEEP_INTERVAL_MS;

  Serial.println("Entering deep sleep...");

  Serial.flush();

  esp_sleep_enable_timer_wakeup(
    (uint64_t)SLEEP_SECONDS * 1000000ULL
  );

  esp_deep_sleep_start();

#endif
}

// ==================================================
// 14. SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println("\n================================");

  Serial.println(" ESP32 SMART TEMPERATURE LOGGER");

  Serial.println(" ALTRION - INTEGRATED PROJECT");

  Serial.println("================================");

#if SIMULATE_SLEEP

  Serial.println("Execution: Wokwi simulation");

#else

  Serial.println("Execution: Physical ESP32");

  Serial.printf(
    "Wake-up reason: %d\n",
    (int)esp_sleep_get_wakeup_cause()
  );

#endif

  // Initialize DHT22.

  dht.begin();

  // Initialize LittleFS.

  initializeStorage();

  // Connect WiFi.

  connectWiFi();

  Serial.println("\nSystem ready!");
}

// ==================================================
// 15. MAIN LOOP
// ==================================================

void loop() {

  wakeCount++;

  Serial.println("\n================================");

  Serial.printf(
    "WAKE CYCLE: %lu\n",
    (unsigned long)wakeCount
  );

  Serial.println("================================");

  // Read sensor data.

  readSensor();

  // Enter sleep mode.

  enterSleep();
}
