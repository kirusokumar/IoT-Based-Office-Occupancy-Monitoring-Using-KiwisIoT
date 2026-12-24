#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Configuration
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// HC-SR04 Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Relay Configuration
#define RELAY_PIN D1

// Most relay modules are active LOW
#define RELAY_ON LOW
#define RELAY_OFF HIGH

// Tank Calibration Values in cm
const float EMPTY_DISTANCE = 100.0;
const float FULL_DISTANCE = 20.0;

// Pump Control Thresholds
const float LOW_LEVEL = 30.0;
const float HIGH_LEVEL = 90.0;

// Measurement Interval
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 5000;

// Pump State
bool pumpState = false;

float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance =
    duration * 0.0343 / 2.0;

  return distance;
}

float calculateWaterLevel(float distance) {

  float level = EMPTY_DISTANCE - distance;

  float totalHeight =
    EMPTY_DISTANCE - FULL_DISTANCE;

  float percentage =
    (level / totalHeight) * 100.0;

  return constrain(percentage, 0, 100);
}

String getTankCondition(float level) {

  if (level >= 90) {
    return "FULL";
  }
  else if (level >= 60) {
    return "NORMAL";
  }
  else if (level >= 30) {
    return "MEDIUM";
  }
  else {
    return "LOW";
  }
}

void setPump(bool state) {

  pumpState = state;

  if (pumpState) {

    digitalWrite(RELAY_PIN, RELAY_ON);

    Serial.println("Water Pump: ON");

  }
  else {

    digitalWrite(RELAY_PIN, RELAY_OFF);

    Serial.println("Water Pump: OFF");

  }
}

void setup() {

  Serial.begin(115200);

  // Initialize Ultrasonic Sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize Relay
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("Smart Overhead Tank Controller Started");

}

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  if (millis() - lastUpdate >= updateInterval) {

    lastUpdate = millis();

    float distance = measureDistance();

    // Sensor Error Handling
    if (distance < 0 ||
        distance > EMPTY_DISTANCE + 20) {

      Serial.println("Ultrasonic Sensor Error");

      // Stop pump when sensor reading is invalid
      setPump(false);

      kiwisiot.send("2", "OFF");
      kiwisiot.send("3", "SENSOR ERROR");

      return;
    }

    // Calculate Water Level
    float waterLevel =
      calculateWaterLevel(distance);

    String condition =
      getTankCondition(waterLevel);

    // Automatic Pump Control
    if (waterLevel <= LOW_LEVEL) {

      setPump(true);

    }
    else if (waterLevel >= HIGH_LEVEL) {

      setPump(false);

    }

    // Serial Monitor
    Serial.print("Water Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Water Level: ");
    Serial.print(waterLevel);
    Serial.println(" %");

    Serial.print("Tank Condition: ");
    Serial.println(condition);

    Serial.print("Pump Status: ");
    Serial.println(pumpState ? "ON" : "OFF");

    // Send Data to KiwisIoT
    kiwisiot.send("0", String(waterLevel));
    kiwisiot.send("1", String(distance));

    kiwisiot.send(
      "2",
      pumpState ? "ON" : "OFF"
    );

    kiwisiot.send("3", condition);

  }

}