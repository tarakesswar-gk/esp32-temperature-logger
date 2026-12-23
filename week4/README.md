# Week 4 – Low Power and Demo

## Project: ESP32 Smart Temperature Logger

### 1. Objective
The objective of this week is to understand low-power operation, sleep intervals, sensor data logging and demonstrate the integrated ESP32 temperature monitoring system.

### 2. Hardware and Software
- ESP32 DevKit V1
- DHT22 temperature and humidity sensor
- Wokwi ESP32 simulator
- Arduino IDE / ESP32 Arduino framework
- LittleFS
- Wi-Fi
- ThingSpeak IoT platform

### 3. Sensor Connections

| DHT22 | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | GPIO 15 |

### 4. Features Implemented
- Temperature and humidity monitoring using DHT22.
- Sensor readings stored in a ring buffer.
- CSV data logging using LittleFS.
- Wi-Fi connectivity.
- Cloud data upload to ThingSpeak.
- Periodic sensor readings with a 10-second software sleep simulation.
- Serial Monitor output displaying readings and timestamps.

### 5. Low-Power Demonstration

The project was tested in Wokwi. Since the simulation environment did not successfully execute the ESP32 deep-sleep example, a 10-second software sleep simulation was used to demonstrate periodic operation.

The actual ESP32 deep-sleep implementation is intended for physical-board testing. Actual current consumption and RTC memory retention were not verified in this Wokwi test.

### 6. Testing Results

- DHT22 temperature reading: 24°C
- Humidity reading: 40%
- Wi-Fi connection: Successful
- LittleFS initialization: Successful after formatting
- CSV logging: Successful
- ThingSpeak upload: Successful
- HTTP response code: 200
- ThingSpeak entry ID: 8 (example from test run)
- Simulated sleep interval: 10 seconds

### 7. Power Budget and Battery-Life Estimation

Wokwi does not provide physical current measurement. Actual battery-life estimation requires the ESP32 datasheet current figures and the selected battery capacity.

For a physical implementation, average current can be estimated using:

Average current = (Active current × Active time + Sleep current × Sleep time) / Total time

Estimated battery life (hours) = Battery capacity (mAh) / Average current (mA)

These are estimation formulas; actual current and battery life have not been measured in this simulation.

### 8. What I Learned
- How periodic sensor monitoring works.
- How ring buffers store recent sensor readings.
- How LittleFS can be used for local data logging.
- How ESP32 connects to Wi-Fi and uploads data to ThingSpeak.
- The purpose of sleep intervals in low-power applications.
- The difference between simulated sleep and actual hardware deep sleep.

### 9. Project Resources
- Wokwi Simulation: https://wokwi.com/projects/484204312712922113
- ThingSpeak Dashboard: https://thingspeak.mathworks.com/channels/3627713


### 10. Conclusion
This project integrates sensor interfacing, local data storage, cloud connectivity and periodic operation into an ESP32-based temperature monitoring system. The Wokwi simulation demonstrates the software functionality, while physical deep-sleep and power-consumption testing remain future work.
