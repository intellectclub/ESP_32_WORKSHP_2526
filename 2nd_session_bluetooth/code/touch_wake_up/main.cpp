#include <Arduino.h>
#include "esp_sleep.h"

#define LED_PIN 16
#define TOUCH_PIN T3 //gpio number 15
#define THRESHOLD 40 

// Variable stored in RTC memory
RTC_DATA_ATTR int wakeCounter = 0;


void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(LED_PIN, OUTPUT);

  // Increase wake‑up counter
  wakeCounter++;

  Serial.print("Wake count: ");
  Serial.println(wakeCounter);

  // Blink LED based on wake count
  for (int i = 0; i < wakeCounter; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(1000);
    digitalWrite(LED_PIN, LOW);
    delay(1000);
  }

  // Enable touch wake‑up
  esp_sleep_enable_touchpad_wakeup();


  
  //Setup sleep wakeup on Touch Pad 3 
  touchSleepWakeUpEnable(TOUCH_PIN,THRESHOLD);
  

  Serial.println("Sleeping again…");
  esp_deep_sleep_start();
}

void loop() {}