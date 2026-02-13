#ifndef HEADER_H
#define HEADER_H

//wifi settings 
#define WIFI_SSID     "intellect"
#define WIFI_PASSWORD "poweredbyideas"

//led pin 
#define LED_PIN 23
//mqtt settings
#define MQTT_SERVER   "LAN IP or mqtt broker" 
#define MQTT_PORT     1883
#define MQTT_TOPIC_PUBLISH    "workshop/state"
#define MQTT_TOPIC_SUBSCRIBE  "workshop/command"

#endif