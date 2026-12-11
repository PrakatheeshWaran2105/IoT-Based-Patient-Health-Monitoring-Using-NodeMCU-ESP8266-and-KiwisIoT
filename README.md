# IoT-Based Patient Health Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Project Overview

The IoT-Based Patient Health Monitoring System is developed using NodeMCU ESP8266 and KiwisIoT. This project collects pulse sensor readings, ambient temperature, humidity, and movement data using different sensors.

The collected data is processed by the NodeMCU ESP8266 and transmitted to the KiwisIoT cloud dashboard through Wi-Fi. An active buzzer provides an audible warning when configured alert conditions are detected.

This project demonstrates how IoT technology can be used for basic health-related sensor monitoring and real-time data visualization.

## Features

- Pulse signal detection and estimated heart rate calculation (BPM).
- Ambient temperature monitoring using DHT11.
- Humidity monitoring using DHT11.
- Movement intensity detection using MPU6050.
- Buzzer-based alert system.
- Real-time cloud data transmission.
- Sensor monitoring through the KiwisIoT dashboard.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| Pulse Sensor (S, +, −) | 1 |
| DHT11 Sensor | 1 |
| MPU6050 Sensor | 1 |
| Active Buzzer | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- DHT Sensor Library
- KiwisIoT Library
- KiwisIoT Cloud Platform

## Circuit Connections

### 1. Pulse Sensor

| Pulse Sensor Pin | NodeMCU ESP8266 |
|---|---|
| S (Signal) | A0 |
| + (VCC) | 3V3 |
| − (GND) | GND |

### 2. DHT11 Sensor

| DHT11 Pin | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 |
| DATA | D4 |
| GND | GND |

### 3. MPU6050 Sensor

| MPU6050 Pin | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

### 4. Active Buzzer

| Buzzer Pin | NodeMCU ESP8266 |
|---|---|
| Positive (+) | D7 through a suitable driver |
| Negative (−) | GND |

**Note:** Check the Pulse Sensor output voltage against the NodeMCU A0 input limit. Use a suitable driver for the buzzer if required.

## Working Principle

1. The Pulse Sensor detects changes in the pulse signal and the NodeMCU estimates the heart rate in BPM.
2. The DHT11 measures surrounding temperature and humidity.
3. The MPU6050 measures acceleration and helps calculate movement intensity.
4. The NodeMCU processes the sensor readings.
5. The system checks the configured alert conditions.
6. The active buzzer activates when an alert condition is detected.
7. Sensor values are transmitted to the KiwisIoT cloud dashboard using Wi-Fi.

## KiwisIoT Dashboard Configuration

Create a dashboard on the KiwisIoT platform and configure the following channels:

| Channel | Parameter | Unit |
|---|---|---|
| 0 | Heart Rate | BPM |
| 1 | Temperature | °C |
| 2 | Humidity | % |
| 3 | Movement Intensity | Relative value |
| 4 | Alert Status | 0 / 1 |

### Dashboard Parameters

- Heart Rate: Displays the estimated pulse rate.
- Temperature: Displays ambient temperature.
- Humidity: Displays surrounding humidity.
- Movement Intensity: Displays the calculated movement value.
- Alert Status: Displays 0 for normal and 1 for warning.

## Alert Conditions

The program uses the following configurable thresholds:

| Parameter | Alert Condition |
|---|---|
| Temperature | Above 38°C |
| Heart Rate | Below 50 BPM |
| Heart Rate | Above 120 BPM |

When an alert condition is detected, the buzzer is activated and the alert status is sent to KiwisIoT.

## Arduino IDE Setup

1. Install Arduino IDE.
2. Install the ESP8266 board package.
3. Install the required DHT and KiwisIoT libraries.
4. Connect NodeMCU ESP8266 to your computer.
5. Open the Arduino source code.
6. Enter your Wi-Fi network name and password.
7. Enter your KiwisIoT dashboard ID.
8. Select the NodeMCU ESP8266 board and the correct COM port.
9. Upload the code.
10. Open Serial Monitor at 115200 baud.

### Wi-Fi Configuration

Update the following lines with your own Wi-Fi credentials:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";
const char* topic = "YOUR_DASHBOARD_ID";
```

## Serial Monitor Output

The Serial Monitor displays the collected sensor readings.

Example:

```text
===== PATIENT HEALTH MONITOR =====
Heart Rate: 89 BPM
Temperature: 30.60 C
Humidity: 66.90 %
Movement Intensity: 0.09
Alert Status: NORMAL
==================================

[TX] KiwisIoT Data:
BPM: 89
Temperature: 30.60
Humidity: 66.90
Movement: 0.09
Alert: 0
```

*The readings above are illustrative sample values.*

## Project Structure

```text
IoT-Based-Patient-Health-Monitoring/
│
├── README.md
│
├── Patient_Health_Monitoring.ino
│
└── Images/
    ├── circuit-diagram.png
    └── dashboard.png
```

## Applications

- Educational IoT monitoring projects.
- Pulse signal monitoring experiments.
- Ambient temperature and humidity monitoring.
- Movement detection experiments.
- IoT-based sensor data visualization.
- Embedded systems learning.

## Future Improvements

- Add more advanced pulse signal processing.
- Integrate additional monitoring sensors.
- Improve dashboard visualization.
- Add historical data analysis.
- Develop notification features for configured alerts.

## Conclusion

This project demonstrates the integration of NodeMCU ESP8266, Pulse Sensor, DHT11, MPU6050, and an active buzzer with the KiwisIoT cloud platform.

It provides a practical learning example of sensor integration, wireless communication, cloud monitoring, and alert generation using IoT technology.

## Important Disclaimer

This project is an educational prototype and is not a certified medical device. The Pulse Sensor provides an experimental heart-rate estimate, while the DHT11 measures ambient temperature and humidity rather than body temperature. The system does not measure blood oxygen saturation (SpO₂) and must not be used for medical diagnosis or emergency monitoring.

Project link:https://www.hackster.io/prakatheesh2105/iot-based-patient-health-monitoring-using-esp8266-kiwisiot-c7e47b

- **KiwisIoT Platform:** https://kiwisiot.in/
- **GitHub – KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects

## License

This project is intended for educational and learning purposes. You may modify and extend it for your own IoT experiments.
