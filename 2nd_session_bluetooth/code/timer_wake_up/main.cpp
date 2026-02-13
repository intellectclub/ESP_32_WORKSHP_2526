#include <Arduino.h>
#include "esp_sleep.h"

// LED pin (GPIO 16 is built-in LED on many ESP32 boards)
#define LED_PIN 16

// Deep sleep time in seconds
#define SLEEP_TIME 10

void setup() {
  Serial.begin(115200);

  // Configure LED pin as output
  pinMode(LED_PIN, OUTPUT);

  // ---- WAKE-UP ACTION ----
  // Turn LED ON to indicate ESP32 is awake
  digitalWrite(LED_PIN, HIGH);
  Serial.println("ESP32 awake - LED ON");

  // Keep LED ON for 1 second
  delay(1000);

  // Turn LED OFF before sleeping
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF - Going to deep sleep");

  // ---- CONFIGURE TIMER WAKE-UP ----
  // Convert seconds to microseconds
  esp_sleep_enable_timer_wakeup(SLEEP_TIME * 1000000ULL);

  Serial.print("Sleeping for ");
  Serial.print(SLEEP_TIME);
  Serial.println(" seconds...");

  // ---- ENTER DEEP SLEEP ----
  esp_deep_sleep_start();
}

void loop() {
  // This will never run
  // ESP32 restarts from setup() after deep sleep
}