# IoT-Based Office Occupancy Monitoring Using KiwisIoT

## Introduction

Monitoring office occupancy is useful for managing workspace utilization, improving energy efficiency, and understanding office activity. Knowing whether an office room is occupied or unoccupied can help organizations manage lighting, air conditioning, and other electrical equipment more efficiently.

In this project, we are developing an **IoT-Based Office Occupancy Monitoring System Using ESP8266 and KiwisIoT**. The system uses a PIR (Passive Infrared) motion sensor to detect human movement inside an office environment.

The ESP8266 NodeMCU collects the motion detection information and determines the office occupancy status. The collected information is transmitted to the KiwisIoT cloud platform through Wi-Fi, allowing users to monitor office activity remotely through an online dashboard.

This project provides a simple and affordable solution for smart office occupancy monitoring using IoT technology.

## Project Overview

The IoT-Based Office Occupancy Monitoring System is designed to detect human movement and monitor activity inside an office environment.

The PIR motion sensor detects changes in infrared radiation caused by moving people. When movement is detected within its sensing range, the sensor generates a HIGH output signal.

The ESP8266 NodeMCU acts as the main controller. It receives the sensor output and updates the office occupancy status.

When motion is detected, the system identifies the office as OCCUPIED. When no additional movement is detected for a predefined period, the occupancy status changes to UNOCCUPIED.

The ESP8266 sends the occupancy status and motion detection information to the KiwisIoT cloud platform, allowing users to monitor office activity remotely.

### Working Flow

1. The PIR sensor monitors the office environment for human movement.
2. The sensor detects movement through changes in infrared radiation.
3. The ESP8266 collects the motion detection signal.
4. The controller updates the office occupancy status.
5. The system identifies the office as occupied or unoccupied based on the configured inactivity period.
6. The ESP8266 transmits the occupancy information to KiwisIoT.
7. Users can remotely monitor office activity through the KiwisIoT dashboard.

## Hardware Components Required

| Component | Quantity |
|---|---|
| ESP8266 NodeMCU | 1 |
| PIR Motion Sensor | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- Wi-Fi Internet Connection
- KiwisIoT Account

## Circuit Connections

The PIR motion sensor is connected to the ESP8266 NodeMCU using jumper wires.

### PIR Motion Sensor to ESP8266 Connections

| PIR Sensor Pin | ESP8266 NodeMCU |
|---|---|
| VCC | Suitable sensor supply |
| GND | GND |
| OUT | D5 (GPIO14) |

The PIR sensor detects movement inside the office and sends a digital output signal to the ESP8266.

**Important Note:** Check the PIR module's operating voltage and output voltage before connecting it to the ESP8266. Ensure that the output signal is compatible with the ESP8266's 3.3V GPIO input. Allow the sensor to stabilize after powering it on.

## How It Works

The system operates through PIR motion detection and cloud-based monitoring.

When the system is powered on, the ESP8266 initializes the PIR sensor and establishes communication with the KiwisIoT platform.

The PIR sensor continuously monitors the surrounding area for movement. When a person enters or moves within the detection range, the sensor detects the change in infrared radiation and generates a HIGH output signal.

The ESP8266 receives the signal and updates the office occupancy status to OCCUPIED.

When no additional movement is detected for the configured inactivity period of 60 seconds, the controller changes the occupancy status to UNOCCUPIED.

The ESP8266 transmits the occupancy status and motion detection information to the KiwisIoT cloud platform through Wi-Fi.

Users can access the KiwisIoT dashboard to remotely monitor office activity and observe the latest occupancy information.

## Applications

- Office occupancy monitoring
- Meeting room monitoring
- Conference room activity monitoring
- Smart workspace management
- Classroom occupancy monitoring
- Educational institutions
- Energy-efficient office management
- IoT-based building monitoring

## Final Output

The completed IoT-Based Office Occupancy Monitoring System provides a simple solution for monitoring human movement inside an office environment.

The PIR motion sensor detects movement, while the ESP8266 processes the sensor output and updates the office occupancy status.

When movement is detected, the system identifies the office as OCCUPIED. When no movement is detected for the configured inactivity period, the status changes to UNOCCUPIED.

The collected information is transmitted to the KiwisIoT cloud platform, where users can monitor office occupancy and motion detection status through an online dashboard.

This project demonstrates how IoT technology can support smarter workspace monitoring and office management.

## KiwisIoT Platform

KiwisIoT is an IoT platform that enables users to connect hardware devices, collect sensor information, and visualize real-time data through cloud dashboards.

- **KiwisIoT Platform:** https://kiwisiot.in
- **KiwisIoT GitHub Projects:** https://github.com/Kiwistron/KiwisIoT-Projects

The KiwisIoT library is included in the GitHub repository.

## Project Reference

**Hackster.io Tutorial:** https://www.hackster.io/kirusokumar/iot-based-office-occupancy-monitoring-using-kiwisiot-2b405a

## Recommendation

This project is a beginner-friendly example of integrating motion detection technology with IoT cloud monitoring.

By combining the ESP8266, PIR motion sensor, and KiwisIoT platform, users can build a simple office occupancy monitoring system and remotely observe workspace activity.

The project can be further extended by integrating door sensors, people-counting sensors, temperature and humidity sensors, and automated lighting systems.

For more accurate occupancy monitoring, additional entry and exit detection sensors or dedicated people-counting technology can be integrated. A PIR sensor detects movement but cannot reliably confirm whether a stationary person remains inside a room.
