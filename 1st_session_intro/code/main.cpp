#include <Arduino.h>
#include"delaying.h"

// Simple Smart Delay Blinky Program
// Blinks LED every second using non-blocking delay

#define LED_PIN 23

bool ledState = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Smart Delay Blinky - LED blinks every second");
}

void loop() {
  // Blink LED every 1 second using smartDelay
  if (delaying::smartDelay(1000)) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    Serial.println(ledState ? "LED ON" : "LED OFF");
  }
}
