# Smart Overhead Tank Controller Using KiwisIoT

## Introduction

Water management is an important part of everyday life, especially in homes, apartments, and industries where overhead water tanks are used for water storage. Manually monitoring water levels and controlling water pumps can sometimes be inconvenient. If a pump continues running after the tank becomes full, water may overflow and cause unnecessary water wastage.

In this project, we are developing a **Smart Overhead Tank Controller Using ESP8266 and KiwisIoT**. The system uses an HC-SR04 ultrasonic sensor to measure the water level inside the overhead tank. An ESP8266 NodeMCU processes the sensor readings and controls the water pump through a relay module.

The system automatically switches the water pump ON when the water level becomes low and switches it OFF when the tank reaches the configured full level.

The ESP8266 also sends water level measurements and pump status information to the KiwisIoT cloud platform through Wi-Fi, allowing users to remotely monitor the overhead tank through an online dashboard.

## Project Overview

The Smart Overhead Tank Controller is designed to monitor the water level inside a storage tank and automatically control the connected water pump.

An HC-SR04 ultrasonic sensor is installed at the top of the tank, facing the water surface. It measures the distance between the sensor and the water using ultrasonic waves.

The ESP8266 calculates the approximate water level percentage using predefined empty and full reference distances. Based on the calculated water level, the controller operates a relay module connected to the water pump.

When the water level decreases below the configured low-level threshold, the pump automatically turns ON. When the water reaches the configured high-level threshold, the pump turns OFF.

The collected information is transmitted to the KiwisIoT cloud platform, where users can monitor water level measurements and pump operation remotely.

### Working Flow

1. The HC-SR04 ultrasonic sensor measures the distance to the water surface.
2. The ESP8266 collects and processes the sensor readings.
3. The controller calculates the approximate water level percentage.
4. When the water level becomes low, the relay activates the water pump.
5. When the tank reaches the configured high-level threshold, the pump automatically switches OFF.
6. The ESP8266 sends water level and pump status information to KiwisIoT.
7. Users can remotely monitor the tank through the KiwisIoT dashboard.

## Hardware Components Required

| Component                 | Quantity    |
| ------------------------- | ----------- |
| ESP8266 NodeMCU           | 1           |
| HC-SR04 Ultrasonic Sensor | 1           |
| Relay Module              | 1           |
| Water Pump                | 1           |
| Jumper Wires              | As required |
| USB Cable                 | 1           |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- Wi-Fi Internet Connection
- KiwisIoT Account

## Circuit Connections

The HC-SR04 ultrasonic sensor and relay module are connected to the ESP8266 NodeMCU using jumper wires.

### HC-SR04 to ESP8266 Connections

| HC-SR04 Pin | ESP8266 NodeMCU                       |
| ----------- | ------------------------------------- |
| VCC         | Suitable 5V supply                    |
| GND         | GND                                   |
| TRIG        | D5 (GPIO14)                           |
| ECHO        | D6 (GPIO12) through a voltage divider |

### Relay Module to ESP8266 Connections

| Relay Module Pin | ESP8266 NodeMCU       |
| ---------------- | --------------------- |
| VCC              | Suitable relay supply |
| GND              | GND                   |
| IN               | D1 (GPIO5)            |

The relay module is used to control the water pump automatically based on the measured water level.

**Important Safety Note:** The HC-SR04 ECHO pin can output 5V, while ESP8266 GPIO pins operate at 3.3V. Use a suitable voltage divider or logic-level shifter before connecting ECHO to the ESP8266.

Select a relay according to the pump's voltage and current requirements. Mains-powered pumps must be connected using properly rated electrical protection and an enclosed switching arrangement installed by a qualified electrician. Never connect a mains-powered pump directly to the ESP8266.

## How It Works

The system operates through ultrasonic distance measurement, automatic relay switching, and cloud-based monitoring.

When the system is powered on, the ESP8266 initializes the ultrasonic sensor and relay module. The HC-SR04 sensor sends ultrasonic waves towards the water surface and measures the time taken for the reflected waves to return.

The ESP8266 calculates the distance between the sensor and the water surface. Using the calibrated empty and full reference distances, the controller calculates the approximate water level percentage.

**Water Level Percentage = ((Empty Distance - Measured Distance) / (Empty Distance - Full Distance)) × 100**

When the water level decreases to 30% or below, the ESP8266 activates the relay and starts the water pump.

As the tank fills, the measured distance decreases. When the water level reaches 90% or above, the controller deactivates the relay and switches OFF the pump.

The ESP8266 also sends the water level percentage, distance measurement, pump status, and tank condition to the KiwisIoT cloud platform.

Users can access the KiwisIoT dashboard to remotely monitor the overhead tank and observe the pump operating status.

## Applications

- Automatic overhead water tank control
- Residential water management
- Apartment water storage monitoring
- Smart building water management
- Agricultural water storage systems
- Automatic water pump switching
- IoT-based water management projects

## Final Output

The completed Smart Overhead Tank Controller provides an automated solution for monitoring water levels and controlling water pumps.

The HC-SR04 ultrasonic sensor measures the water level, while the ESP8266 calculates the approximate water level percentage and controls the relay module.

When the tank water level becomes low, the pump automatically turns ON. When the tank reaches the configured high-level threshold, the pump switches OFF.

The collected measurements and pump status are transmitted to the KiwisIoT cloud platform, allowing users to monitor the system remotely through an online dashboard.

This project demonstrates how IoT technology can help reduce manual pump operation and support smarter water management.

## KiwisIoT Platform

KiwisIoT is an IoT platform that enables users to connect hardware devices, collect sensor information, and visualize real-time data through cloud dashboards.

- **KiwisIoT Platform:** [https://kiwisiot.in](https://kiwisiot.in)
- **KiwisIoT GitHub Projects:** [https://github.com/Kiwistron/KiwisIoT-Projects](https://github.com/Kiwistron/KiwisIoT-Projects)

The KiwisIoT library is included in the GitHub repository.

## Recommendation

This project is a beginner-friendly example of integrating ultrasonic sensing, automatic pump control, and IoT cloud monitoring.

By combining the ESP8266, HC-SR04 ultrasonic sensor, relay module, and KiwisIoT platform, users can build a smart water tank monitoring and control system.

The project can be further improved by integrating dry-run protection, independent overflow protection, pump fault detection, manual override, and water usage monitoring.

For real-world installations, a suitable waterproof industrial level sensor and independent safety mechanisms are recommended for reliable operation.
