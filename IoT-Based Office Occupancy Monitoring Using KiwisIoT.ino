#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Configuration
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// PIR Sensor Configuration
#define PIR_PIN D5

// Occupancy Monitoring
const unsigned long occupiedTimeout = 60000;

// Dashboard Update Interval
const unsigned long updateInterval = 5000;

// Timing Variables
unsigned long lastMotionTime = 0;
unsigned long lastUpdate = 0;

// Occupancy State
bool occupied = false;
bool previousMotion = false;

void setup() {

  Serial.begin(115200);

  // Initialize PIR Sensor
  pinMode(PIR_PIN, INPUT);

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("IoT-Based Office Occupancy Monitoring Started");

  Serial.println("Waiting for PIR Sensor Stabilization");

}

void loop() {

  // Maintain KiwisIoT Connection
  kiwisiot.run();

  // Read PIR Sensor
  bool motionDetected = digitalRead(PIR_PIN);

  // Update Motion Detection Time
  if (motionDetected) {

    lastMotionTime = millis();

    occupied = true;

  }

  // Check Occupancy Timeout
  else {

    if (millis() - lastMotionTime >= occupiedTimeout) {

      occupied = false;

    }

  }

  // Detect Motion State Changes
  if (motionDetected != previousMotion) {

    previousMotion = motionDetected;

    if (motionDetected) {

      Serial.println("Motion Detected");

    } 
    else {

      Serial.println("No Motion Detected");

    }

  }

  // Dashboard Update
  if (millis() - lastUpdate >= updateInterval) {

    lastUpdate = millis();

    String occupancyStatus =
      occupied ? "OCCUPIED" : "UNOCCUPIED";

    String motionStatus =
      motionDetected ? "MOTION DETECTED" : "NO MOTION";

    Serial.print("Office Status: ");
    Serial.println(occupancyStatus);

    Serial.print("Motion Status: ");
    Serial.println(motionStatus);

    // Send Data to KiwisIoT
    kiwisiot.send("0", occupancyStatus);

    kiwisiot.send("1", motionStatus);

    kiwisiot.send(
      "2",
      occupied ? "1" : "0"
    );

    Serial.println("--------------------------");

  }

}
