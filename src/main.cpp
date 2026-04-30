#include <Arduino.h>
#include "Relay.h"
#include "RTC.h"
#include "PZEMSensor.h"
#include "LCD.h"
#include "Protection.h"
#include "MQTTClient.h"
#include "EEPROMManager.h"

// Pin selection
Relay relay(5);
RTCModule rtc;
PZEMSensor pzem(Serial2);
LCDModule lcd(0x27, 16, 2);

MQTTClient mqtt(
    "YourSSID",
    "YourWiFiPassword",
    "m12.cloudmqtt.com",
    1883,
    "yourMQTTusername",
    "yourMQTTpassword"
);

EEPROMManager eeprom;
Protection protection(&relay, &pzem, &lcd, &mqtt, 5.0, 250.0, 1000.0);

// Buttons
#define BUTTON_ON 12
#define BUTTON_OFF 13

// EEPROM addresses
#define ENERGY_ADDR 0
#define RELAY_ADDR  20
#define FAULT_ADDR  40
#define ON_HOUR_ADDR 80
#define ON_MIN_ADDR 84
#define ON_EN_ADDR 88
#define OFF_HOUR_ADDR 90
#define OFF_MIN_ADDR 94
#define OFF_EN_ADDR 98

// MQTT callback
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String msg;
    for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

    if (msg == "ON") {
        if (protection.getFaultState() == SHORT_CIRCUIT || protection.getFaultState() == OVERLOAD) {
            lcd.printLine(0, "⚡ Relay LOCKED ⚡");
            mqtt.publish("energy/alert", "⚡ Cannot turn ON: Fault lockout ⚡");
        } else {
            protection.turnOnWithInrush();
        }
    } 
    else if (msg == "OFF") {
        relay.off();
        lcd.printLine(0, "Relay: OFF");
    } 
    else if (msg == "RESET") {
        protection.clearFault();
    }
}

// Task: read sensors
void taskReadSensors(void* pvParameters) {
    while (1) {
        float v = pzem.getVoltage();
        float c = pzem.getCurrent();
        float p = pzem.getPower();
        float e = pzem.getEnergy();

        lcd.printLine(0, "V:" + String(v) + " C:" + String(c));
        lcd.printLine(1, "P:" + String(p) + " E:" + String(e));

        mqtt.publish("energy/data", "V:" + String(v) + " C:" + String(c) + " P:" + String(p) + " E:" + String(e));

        eeprom.saveFloat(ENERGY_ADDR, e);
        eeprom.saveBool(RELAY_ADDR, relay.getState());
        eeprom.saveInt(FAULT_ADDR, protection.getFaultState());

        protection.check();

        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
}

// Task: manual buttons
void taskButtons(void* pvParameters) {
    while (1) {
        if (digitalRead(BUTTON_ON) == LOW) {
            if (protection.getFaultState() == NONE || protection.getFaultState() == ENERGY_EXCEEDED) {
                protection.turnOnWithInrush();
            } else {
                lcd.printLine(0, "⚡ Relay LOCKED ⚡");
            }
        }
        if (digitalRead(BUTTON_OFF) == LOW) {
            relay.off();
            lcd.printLine(0, "Relay: OFF (Button)");
        }
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

// Task: scheduler
void taskScheduler(void* pvParameters) {
    while (1) {
        DateTime now = rtc.now();
        int hour = now.hour();
        int minute = now.minute();

        int onHour = eeprom.readInt(ON_HOUR_ADDR);
        int onMinute = eeprom.readInt(ON_MIN_ADDR);
        bool onEnabled = eeprom.readBool(ON_EN_ADDR);

        int offHour = eeprom.readInt(OFF_HOUR_ADDR);
        int offMinute = eeprom.readInt(OFF_MIN_ADDR);
        bool offEnabled = eeprom.readBool(OFF_EN_ADDR);

        if (onEnabled && hour == onHour && minute == onMinute) {
            if (protection.getFaultState() != SHORT_CIRCUIT && protection.getFaultState() != OVERLOAD) {
                protection.turnOnWithInrush();
            }
        }
        if (offEnabled && hour == offHour && minute == offMinute) {
            relay.off();
            lcd.printLine(0, "Relay: OFF (Sched)");
        }

        vTaskDelay(60000 / portTICK_PERIOD_MS);
    }
}

void setup() {
    Serial.begin(115200);
    relay.begin();
    rtc.begin();
    pzem.begin(16, 17);
    lcd.begin();
    eeprom.begin(128);

    pinMode(BUTTON_ON, INPUT_PULLUP);
    pinMode(BUTTON_OFF, INPUT_PULLUP);

    mqtt.begin();
    mqtt.setCallback(mqttCallback);
    mqtt.subscribe("energy/control");

    xTaskCreate(taskReadSensors, "ReadSensors", 4096, NULL, 1, NULL);
    xTaskCreate(taskButtons, "Buttons", 2048, NULL, 1, NULL);
    xTaskCreate(taskScheduler, "Scheduler", 2048, NULL, 1, NULL);

    relay.off();
}

void loop() {
    mqtt.loop();
}
