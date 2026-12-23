# Week 3 – Web Dashboard

**Project:** ESP32 Temperature Logger  
**Track:** Embedded Systems – Beginner  
**Platform:** ESP32 DevKit V1 (Wokwi Simulator)

## 1. Objective

To extend the ESP32 Temperature Logger by integrating Wi-Fi connectivity and cloud-based IoT monitoring, allowing temperature and humidity readings to be viewed remotely through a mobile-friendly dashboard.

## 2. Components Used

- ESP32 DevKit V1
- DHT22 Temperature and Humidity Sensor
- Wokwi Online Simulator

## 3. Technologies Used

- Arduino C++
- ESP32 Wi-Fi Station Mode
- HTTP POST Communication
- ThingSpeak IoT Cloud
- JSON Data Feed

## 4. Pin Connections

| DHT22 Pin | ESP32 Pin |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 15 |
| NC | Not connected |
| GND | GND |

## 5. Implementation

1. Configured ESP32 to connect to the Wokwi-GUEST Wi-Fi network.
2. Collected temperature and humidity readings using the DHT22 sensor.
3. Transmitted sensor readings to ThingSpeak using HTTP POST requests.
4. Configured two cloud data fields for temperature and humidity.
5. Visualized sensor readings through ThingSpeak live charts.
6. Used the ThingSpeak JSON feed to access recorded sensor data.
7. Accessed the public dashboard from a mobile phone.

## 6. Data Configuration

- Field 1: Temperature (°C)
- Field 2: Humidity (%)
- Data upload interval: 20 seconds

## 7. Project Links

- Wokwi Simulation: https://wokwi.com/projects/484179359761957889
- ThingSpeak Public Dashboard: https://thingspeak.mathworks.com/channels/3627713
- JSON Endpoint: https://api.thingspeak.com/channels/3627713/feeds.json?results=10
  

## 8. Screenshots and Evidence

The screenshots folder contains:

- ESP32 Wi-Fi connection.
- DHT22 sensor readings.
- Successful HTTP data uploads.
- ThingSpeak temperature and humidity charts.
- JSON endpoint response.
- Mobile dashboard view.

## 9. Result

Successfully implemented a cloud-connected ESP32 temperature and humidity monitoring system using Wi-Fi and HTTP communication. Sensor readings are uploaded to ThingSpeak and displayed through graphical charts, with recorded data accessible through a JSON endpoint.

## 10. Conclusion

This project demonstrates the integration of embedded systems, wireless communication, cloud-based IoT monitoring and data visualization using the ESP32 and DHT22 sensor.
