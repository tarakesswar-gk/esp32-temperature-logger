
#include "DHT.h"

// Sensor configuration
#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

void setup() {
  Serial.begin(115200);

  dht.begin();

  Serial.println("ESP32 Temperature Logger");
  Serial.println("Starting sensor...");
}

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    // Handle sensor reading errors
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Sensor read failed!");
      return;
    }

    // Display temperature
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" °C | Humidity: ");

    // Display humidity
    Serial.print(humidity);
    Serial.println(" %");
  }
}
