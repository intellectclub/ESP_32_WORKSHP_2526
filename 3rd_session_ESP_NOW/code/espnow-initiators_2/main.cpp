#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

// Push button pin
#define BUTTON_PIN 5

// Identifier (unique per transmitter)
int ident = 1;

// Responder MAC Address    A8:42:E3:49:8D:D8
uint8_t broadcastAddress[] = {0xA8, 0x42, 0xE3, 0x49, 0x8D, 0xD8};

// Define data structure
typedef struct struct_message {
  int buttonState; // 1 for HIGH, 0 for LOW
  int id;          // Transmitter ID
} struct_message;

// Create structured data object
struct_message myData;

// Peer info
esp_now_peer_info_t peerInfo;

// Callback when data is sent
void OnDataSent(const uint8_t *macAddr, esp_now_send_status_t status) { 
  Serial.print("Last Packet Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail"); 
}

void setup() {
  Serial.begin(115200);

  // Initialize button pin
  pinMode(BUTTON_PIN, INPUT);

  // Set ESP32 WiFi mode to STA
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register send callback
  esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent));

  // Add peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  // Read button state
  int state = digitalRead(BUTTON_PIN);

  // Update structured data
  myData.buttonState = state;
  myData.id = ident;

  // Send data
  esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));

  Serial.print("Button State: ");
  Serial.println(state);

  delay(200); // small delay to avoid flooding ESP-NOW
}
