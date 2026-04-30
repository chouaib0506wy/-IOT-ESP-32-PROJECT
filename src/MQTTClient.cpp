#include "MQTTClient.h"

MQTTClient::MQTTClient(const char* ssid, const char* password,
                       const char* server, int port,
                       const char* user, const char* pass)
    : ssid(ssid), password(password),
      mqtt_server(server), mqtt_port(port),
      mqtt_user(user), mqtt_pass(pass),
      client(espClient) {}

void MQTTClient::begin() {
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("WiFi connected");

    client.setServer(mqtt_server, mqtt_port);

    while (!client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
            Serial.println("connected");
        } else {
            Serial.print("failed, rc=");
            Serial.print(client.state());
            delay(2000);
        }
    }
}

void MQTTClient::loop() {
    if (!client.connected()) {
        begin(); // reconnect if disconnected
    }
    client.loop();
}

void MQTTClient::publish(const char* topic, const String& payload) {
    client.publish(topic, payload.c_str());
}

void MQTTClient::subscribe(const char* topic) {
    client.subscribe(topic);
}

void MQTTClient::setCallback(MQTT_CALLBACK_SIGNATURE) {
    client.setCallback(callback);
}

