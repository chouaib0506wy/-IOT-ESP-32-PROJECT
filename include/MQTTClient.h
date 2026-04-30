#ifndef MQTTCLIENT_H
#define MQTTCLIENT_H

#include <WiFi.h>
#include <PubSubClient.h>

class MQTTClient {
private:
    const char* ssid;
    const char* password;
    const char* mqtt_server;
    int mqtt_port;
    const char* mqtt_user;
    const char* mqtt_pass;

    WiFiClient espClient;
    PubSubClient client;

public:
    MQTTClient(const char* ssid, const char* password,
               const char* server, int port,
               const char* user, const char* pass);

    void begin();
    void loop();
    void publish(const char* topic, const String& payload);
    void subscribe(const char* topic);
    void setCallback(MQTT_CALLBACK_SIGNATURE);
};
#endif
