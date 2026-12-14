
# Week 1 - Read the Sensor

## Project
ESP32 Temperature Logger

## Objective
Measure temperature and humidity using ESP32
and DHT22.

## Components
- ESP32 DevKit
- DHT22 Sensor
- Wokwi Simulator

## Pin Connections
- VCC -> 3V3
- DATA -> GPIO 15
- GND -> GND
- NC -> Not connected

## Implementation
- Installed Adafruit DHT sensor library.
- Configured GPIO 15.
- Read temperature and humidity.
- Printed readings every 2 seconds.
- Handled failed sensor readings using isnan().

## Testing
Tested the ESP32 and DHT22 simulation using
the Wokwi Serial Monitor.

## Learning Outcomes
- ESP32 GPIO
- DHT22 sensor interfacing
- Arduino C++ basics
- Sensor library usage
- Serial communication
- Error handling

## Wokwi Project Link
https://wokwi.com/projects/483416760558453761

## Deliverables
- sketch.ino
- diagram.json
- serial-output.png
- circuit.png
