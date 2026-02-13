#include "mqtt_handler.h"
#include"header.h"
#include"globals.h"

namespace mqtt_utils
{

    
    void setup_wifi()
{
 delay(10);
  // We start by connecting to a WiFi network
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
}
Serial.println("");
Serial.println("WiFi connected");
Serial.println("IP address: ");
Serial.println(WiFi.localIP());
}

void connect_mqtt()
{
    while (!client.connected()) {
        if (client.connect("ESP32_Client")) {
            
            client.subscribe(MQTT_TOPIC_SUBSCRIBE);
        } else {
            delay(2000);
        }
    }
}

void send_mqtt(String msg)
{
    client.publish(MQTT_TOPIC_PUBLISH, msg.c_str());
}

//msg is the whole payload
void call_back(String msg)
{
    msg.trim();
    
    if(msg == "ON")
    {   
       led_state = true;
       digitalWrite(LED_PIN,led_state);
    }
    else if (msg == "OFF")
    {
        led_state = false;
       digitalWrite(LED_PIN,led_state);

    }
    else if (msg == "TOGGLE")
    {
        led_state = ! led_state;
       digitalWrite(LED_PIN,led_state);

    }
    else 
    {
        Serial.println("wrong command !");
    }
    
}

}
