#include <Arduino.h>
#include "BluetoothSerial.h"

// Create a Bluetooth Serial object
// This enables Classic Bluetooth (SPP)
BluetoothSerial SerialBT;

// Define the LED GPIO pin
#define LED_PIN 16

void setup() {

  // Configure LED pin as output
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);   // LED OFF at startup

  // Start USB serial communication (for debugging)
  Serial.begin(115200);

  // Start Classic Bluetooth with a device name
  // This name will appear in the Android Bluetooth list
  SerialBT.begin("ESP32_LED_BT"); //use unique naming
  Serial.println("ESP32 Classic Bluetooth started");
  Serial.println("Pair with device name: ESP32_LED_BT");
}

void loop() {

  // Check if data is received from Bluetooth
  if (SerialBT.available()) {

    // Read one character sent from the phone
    char command = SerialBT.read();

    /*
      Expected commands:
      '1' -> Turn LED ON
      '0' -> Turn LED OFF
    */

    if (command == '1') {
      digitalWrite(LED_PIN, HIGH);   // LED ON
      SerialBT.println("LED ON");    // Feedback to phone
      Serial.println("LED ON command received");
    }
    else if (command == '0') {
      digitalWrite(LED_PIN, LOW);    // LED OFF
      SerialBT.println("LED OFF");   // Feedback to phone
      Serial.println("LED OFF command received");
    }
    else {
      // If an unknown command is received
      SerialBT.println("Unknown command");
      Serial.println("Unknown command received");
    }
  }
}
