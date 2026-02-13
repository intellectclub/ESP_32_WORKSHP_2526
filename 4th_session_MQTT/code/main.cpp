#include <Arduino.h>
#include "delaying.h"
#include <WiFi.h>
#include "mqtt_handler.h"
#include "globals.h"
#include "header.h"


//time between each reading
unsigned long interval = 5000; //15 seconds
//the default state of the LED
bool led_state = false;

//creating the esp client
WiFiClient espClient;
PubSubClient client(espClient);

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    //just to see the received message
    Serial.print("Message: ");
    String msg = "";
    for (int i = 0; i < length; i++) {
      msg = msg + (char)payload[i];
      Serial.print((char)payload[i]);
      }
    Serial.println();
    //now go ahead and call the actual callback function
    Serial.println("message recieved :" + msg);
    mqtt_utils::call_back(msg);
}



void setup()
{
  //initialize the esp
  Serial.begin(115200);
  delay(2000);
  //setup the LED
  pinMode(LED_PIN,OUTPUT);
  Serial.println("ESP started !");
  //wifi setup
  mqtt_utils::setup_wifi();
  client.setServer(MQTT_SERVER, MQTT_PORT);
  Serial.print("server set ! ");
  //connect to mqtt 
  mqtt_utils::connect_mqtt();
  Serial.print("mqtt connected!");
  mqtt_utils::send_mqtt("i am on !");
  client.setCallback(mqttCallback);
}
void loop()
{
  if (!client.connected()) {
        mqtt_utils::connect_mqtt();
    }
  client.loop();
  //loop for periodic reading
  if (delaying::smartDelay(interval)) 
  {
    //send the state of the LED
    Serial.println("publishing a message now");
    mqtt_utils::send_mqtt(String(led_state));
    //get led state
  }
}