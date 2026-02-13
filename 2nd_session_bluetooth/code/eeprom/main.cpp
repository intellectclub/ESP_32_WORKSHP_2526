#include <Arduino.h>
#include <EEPROM.h>

// Size of EEPROM to use (1 byte is enough to store LED state: 0 or 1)
#define EEPROM_SIZE 1

// Touch pin definition
// T0 corresponds to GPIO 4 on ESP32
#define TOUCH_PIN T0

// LED connected to GPIO 16
const int ledPin = 16;

// Touch threshold value
// If touchRead() value goes BELOW this number → touch detected
// This value may change depending on environment and board
const int touchThreshold = 40;

// -------------------- Variables --------------------

// Variable to store LED state (LOW = OFF, HIGH = ON)
int ledState = LOW;

// Used to detect a "new touch" (rising edge detection)
bool lastTouchState = false;

void setup() {
  Serial.begin(115200);

  // Initialize EEPROM memory
  // Must be called before read/write operations
  EEPROM.begin(EEPROM_SIZE);

  // Configure LED pin as output
  pinMode(ledPin, OUTPUT);

  // -------- RESTORE SAVED STATE --------
  // Read previously saved LED state from EEPROM address 0
  ledState = EEPROM.read(0);

  // Apply restored state to LED
  digitalWrite(ledPin, ledState);

  Serial.println("ESP32 Touch LED Toggle with EEPROM");
  Serial.print("Restored LED state: ");
  Serial.println(ledState ? "ON" : "OFF");
}

void loop() {
  // Read raw value from touch sensor
  int touchValue = touchRead(TOUCH_PIN);

  // Convert analog-like touch value into digital state
  // TRUE  → finger touching
  // FALSE → no touch
  bool currentTouchState = (touchValue < touchThreshold);

  // -------- TOUCH DETECTION LOGIC --------
  // Detect only the moment when touch STARTS
  // (prevents multiple toggles while finger is still touching)
  if (currentTouchState && !lastTouchState) {

    // Toggle LED state
    ledState = !ledState;

    // Apply new LED state
    digitalWrite(ledPin, ledState);

    // -------- SAVE STATE TO EEPROM --------
    // Store LED state in EEPROM address 0
    EEPROM.write(0, ledState);

    // Commit is REQUIRED on ESP32 to actually save data
    EEPROM.commit();

    Serial.print("Touched! LED is now: ");
    Serial.println(ledState ? "ON" : "OFF");
  }

  // Save current touch state for next loop iteration
  lastTouchState = currentTouchState;

  // Small delay to stabilize readings and reduce CPU usage
  delay(50);
}
