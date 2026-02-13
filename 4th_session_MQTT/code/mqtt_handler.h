#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H
#include <Arduino.h>
#include <WiFi.h>
#include <header.h>
#include <PubSubClient.h>

extern PubSubClient client;

namespace mqtt_utils
{
    
    void setup_wifi();
    void connect_mqtt();
    void call_back(String);
    void send_mqtt(String);
};
#endif
