#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>

// LED pin (built-in LED)
const int ledPin = 2;

// Structure to match sender
typedef struct struct_message {
    bool ledState; // true = ON, false = OFF
} struct_message;

// Create struct to store received data
struct_message myData;

// Callback function executed when data is received
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
    memcpy(&myData, incomingData, sizeof(myData));

    // Set LED according to received command
    digitalWrite(ledPin, myData.ledState ? HIGH : LOW);

    // Debug prints
    Serial.print("Received LED command: ");
    Serial.println(myData.ledState ? "ON" : "OFF");
}

void setup() {
    // Initialize Serial Monitor
    Serial.begin(115200);

    // Initialize LED pin
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW); // start OFF

    // Set device as Wi-Fi Station
    WiFi.mode(WIFI_STA);
    WiFi.begin();
    delay(500);
 
    Serial.print("ESP32 MAC Address: ");
    Serial.println(WiFi.macAddress());

    // Init ESP-NOW
    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    // Register receive callback
    esp_now_register_recv_cb(OnDataRecv);

    Serial.println("Receiver ready");
}

void loop() {
    // Nothing needed here, all handled by callback
}
