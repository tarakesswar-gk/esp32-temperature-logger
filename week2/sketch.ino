
#include <Arduino.h>
#include <DHT.h>
#include <FS.h>
#include <LittleFS.h>

// =================================
// DHT22 SENSOR CONFIGURATION
// =================================

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// =================================
// RING BUFFER CONFIGURATION
// =================================

const int BUFFER_SIZE = 5;

float temperatureBuffer[BUFFER_SIZE];
float humidityBuffer[BUFFER_SIZE];
unsigned long timeBuffer[BUFFER_SIZE];

int writeIndex = 0;
int readingsStored = 0;

// =================================
// TIMING CONFIGURATION
// =================================

const unsigned long READ_INTERVAL = 2000;
const unsigned long SAVE_INTERVAL = 10000;

unsigned long lastReadTime = 0;
unsigned long lastSaveTime = 0;

// =================================
// LITTLEFS CONFIGURATION
// =================================

const char *fileName = "/temperature_log.csv";

bool filesystemReady = false;

// Function declarations
void readSensor();
void storeReading(float temp, float hum, unsigned long timestamp);
bool saveData();
void displaySavedData();

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 TEMPERATURE LOGGER");
  Serial.println("========================");

  dht.begin();

  Serial.println("DHT22 Sensor Initialized");

  // Initialize LittleFS
  if (!LittleFS.begin(true)) {

    Serial.println("LittleFS initialization failed!");

    while (true) {
      delay(1000);
    }
  }

  filesystemReady = true;

  Serial.println("LittleFS initialized successfully!");

  // Create CSV file if it does not exist
  if (!LittleFS.exists(fileName)) {

    File file = LittleFS.open(fileName, FILE_WRITE);

    if (file) {

      file.println(
        "Timestamp_ms,Temperature_C,Humidity_percent"
      );

      file.close();

      Serial.println("CSV file created successfully!");
    }
    else {
      Serial.println("CSV file creation failed!");
    }
  }

  lastReadTime = millis();
  lastSaveTime = millis();

  Serial.println("Logger Started Successfully!");
  Serial.println("Reading interval: 2 seconds");
  Serial.println("Saving interval: 10 seconds");
  Serial.println("Buffer size: 5 readings");
  Serial.println("Type P to display saved data.");

}

// =================================
// MAIN LOOP
// =================================

void loop() {

  unsigned long currentTime = millis();

  // Read sensor every 2 seconds
  if (currentTime - lastReadTime >= READ_INTERVAL) {

    lastReadTime = currentTime;

    readSensor();
  }

  // Save data every 10 seconds
  if (currentTime - lastSaveTime >= SAVE_INTERVAL) {

    if (saveData()) {
      lastSaveTime = currentTime;
    }
  }

  // Serial command to display saved data
  if (Serial.available()) {

    char command = Serial.read();

    if (command == 'p' || command == 'P') {
      displaySavedData();
    }
  }

}

// =================================
// READ SENSOR
// =================================

void readSensor() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  unsigned long timestamp = millis();

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("Sensor reading failed!");

    return;
  }

  Serial.println("------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Timestamp: ");
  Serial.print(timestamp);
  Serial.println(" ms");

  storeReading(temperature, humidity, timestamp);

}

// =================================
// STORE DATA IN RING BUFFER
// =================================

void storeReading(float temp, float hum,
                  unsigned long timestamp) {

  temperatureBuffer[writeIndex] = temp;
  humidityBuffer[writeIndex] = hum;
  timeBuffer[writeIndex] = timestamp;

  if (readingsStored < BUFFER_SIZE) {
    readingsStored++;
  }

  writeIndex = (writeIndex + 1) % BUFFER_SIZE;

  // Find oldest reading
  int startIndex =
    (writeIndex - readingsStored + BUFFER_SIZE) % BUFFER_SIZE;

  Serial.println("Ring Buffer Contents:");

  for (int i = 0; i < readingsStored; i++) {

    int index = (startIndex + i) % BUFFER_SIZE;

    Serial.print("Reading ");
    Serial.print(i + 1);

    Serial.print(" | Time: ");
    Serial.print(timeBuffer[index]);

    Serial.print(" ms | Temperature: ");
    Serial.print(temperatureBuffer[index], 2);

    Serial.print(" C | Humidity: ");
    Serial.print(humidityBuffer[index], 2);

    Serial.println(" %");
  }

  Serial.print("Buffer: ");
  Serial.print(readingsStored);
  Serial.print("/");
  Serial.println(BUFFER_SIZE);

}

// =================================
// SAVE DATA TO LITTLEFS
// =================================

bool saveData() {

  if (!filesystemReady) {
    Serial.println("LittleFS unavailable!");
    return false;
  }

  if (readingsStored == 0) {
    Serial.println("No readings available!");
    return true;
  }

  File file = LittleFS.open(fileName, FILE_APPEND);

  if (!file) {
    Serial.println("Unable to open CSV file!");
    return false;
  }

  Serial.println();
  Serial.println("Saving data to LittleFS...");

  int startIndex =
    (writeIndex - readingsStored + BUFFER_SIZE) % BUFFER_SIZE;

  int savedCount = 0;

  for (int i = 0; i < readingsStored; i++) {

    int index = (startIndex + i) % BUFFER_SIZE;

    file.print(timeBuffer[index]);
    file.print(",");

    file.print(temperatureBuffer[index], 2);
    file.print(",");

    file.println(humidityBuffer[index], 2);

    savedCount++;
  }

  file.flush();
  file.close();

  Serial.println("Data saved successfully!");

  Serial.print("Records saved: ");
  Serial.println(savedCount);

  // Clear buffer after successful save
  readingsStored = 0;

  Serial.println("Ring buffer cleared.");
  Serial.println();

  return true;

}

// =================================
// DISPLAY SAVED DATA
// =================================

void displaySavedData() {

  if (!filesystemReady) {
    Serial.println("LittleFS unavailable!");
    return;
  }

  File file = LittleFS.open(fileName, FILE_READ);

  if (!file) {
    Serial.println("Unable to open saved file!");
    return;
  }

  Serial.println();
  Serial.println("========= SAVED DATA =========");

  while (file.available()) {
    Serial.write(file.read());
  }

  file.close();

  Serial.println();
  Serial.println("======= END OF DATA ==========");
  Serial.println();

}
