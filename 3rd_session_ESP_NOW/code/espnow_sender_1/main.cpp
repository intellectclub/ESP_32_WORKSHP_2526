#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// LED pin
#define LED_PIN 2   // change to the pin where your LED is connected

// Define data structure matching the initiator
typedef struct struct_message {
  int buttonState; // 1 = HIGH, 0 = LOW
  int id;          // transmitter ID (optional)
} struct_message;

// Create structured data object
struct_message myData;

// Callback function to receive data
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  // Copy incoming data to our struct
  memcpy(&myData, incomingData, sizeof(myData));

  // Control LED
  digitalWrite(LED_PIN, myData.buttonState);

  // Print state for debugging
  Serial.print("Received from ID ");
  Serial.print(myData.id);
  Serial.print(": Button State = ");
  Serial.println(myData.buttonState);
}

void setup() {
  // Set up Serial Monitor
  Serial.begin(115200);

  // Set LED pin as output
  pinMode(LED_PIN, OUTPUT);

  // Start ESP32 in Station mode
  WiFi.mode(WIFI_STA);
  WiFi.begin();
  delay(500);

  Serial.print("Responder mac address : ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register callback function
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
}

void loop() {
  // Nothing to do here; LED is controlled in the callback
}
