# ESP32 Temperature Data Logger – Week 2

## Project Overview
This project uses an ESP32 and DHT22 sensor to measure temperature and humidity and store the readings in memory and flash storage.

## Components Used
- ESP32 DevKit V1
- DHT22 Temperature and Humidity Sensor
- Wokwi Simulator

## Features Implemented
1. Reads temperature and humidity from the DHT22 sensor.
2. Stores the latest five readings using a circular (ring) buffer.
3. Records timestamps using ESP32 uptime (`millis()`).
4. Saves sensor readings to flash storage using LittleFS.
5. Stores data in CSV format.
6. Displays saved data through the Serial Monitor.

## Hardware Connections

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 15 |
| GND | GND |

## Storage
- Filesystem: LittleFS
- File: `/temperature_log.csv`
- Reading interval: 2 seconds
- Save interval: 10 seconds

## Testing
The project was tested using the Wokwi ESP32 simulator. Temperature and humidity readings were successfully collected, stored in a ring buffer and saved to LittleFS.

## Sample Data
Refer to `temperature_log.csv` for sample saved readings.

## Simulation
Wokwi Project Link: https://wokwi.com/projects/483416760558453761
