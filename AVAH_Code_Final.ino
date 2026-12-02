#include <Wire.h>
#include "DFRobot_DF2301Q.h"

const uint8_t RELAY_PIN = 7;
const uint8_t RELAY_ON  = LOW;
const uint8_t RELAY_OFF = HIGH;

DFRobot_DF2301Q_I2C voiceModule;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  while (!voiceModule.begin()) {
    Serial.println("Voice module not found");
    delay(2000);
  }
  Serial.println("Voice recognition module ready");
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println("Relay module ready.");
}

void loop() {
  uint8_t commandID = voiceModule.getCMDID();
  if (commandID != 0) {
    Serial.print("Command Received ID: ");
    Serial.println(commandID);

    switch (commandID) {
      case 5:
        digitalWrite(RELAY_PIN, RELAY_OFF);
        Serial.println("Action executed: WATER IS NOW ON");
        break;

      case 6:
        digitalWrite(RELAY_PIN, RELAY_ON);
        Serial.println("Action executed: WATER IS NOW OFF");
        break;

      case 7: // Extra command that turns water off for testing purposes
        digitalWrite(RELAY_PIN, RELAY_ON);
        Serial.println("Action executed: WATER IS NOW OFF");
        break;

      default:
        Serial.println("Command recognized, but it matches a different ID.");
        break;
    delay(800);
    }
  }
  delay(100);
}
