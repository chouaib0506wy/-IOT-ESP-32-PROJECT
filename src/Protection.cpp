#include "Protection.h"
#include <Arduino.h>

Protection::Protection(Relay* r, PZEMSensor* p, LCDModule* l, MQTTClient* m,
                       float cLimit, float vLimit, float eLimit)
    : relay(r), pzem(p), lcd(l), mqtt(m),
      currentLimit(cLimit), voltageLimit(vLimit), energyLimit(eLimit),
      faultState(NONE) {}

void Protection::turnOnWithInrush() {
    relay->on();
    lcd->printLine(0, "Relay: ON (Inrush)");

    // Disable protection checks for 3 seconds
    ignoreReadingsUntil = millis() + 3000;

    // FreeRTOS-friendly delay
    vTaskDelay(3000 / portTICK_PERIOD_MS);

    lcd->printLine(0, "Relay: ON");
}

void Protection::check() {
    // Skip protection during inrush
    if (millis() < ignoreReadingsUntil) {
        return;
    }

    float current = pzem->getCurrent();
    float voltage = pzem->getVoltage();
    float energy  = pzem->getEnergy();

    // Overload protection
    if (current > currentLimit) {
        relay->off();
        faultState = OVERLOAD;
        lcd->printLine(0, "⚡ Overload ⚡");
        mqtt->publish("energy/alert", "Overload detected, relay OFF");
        return;
    }

    // Short circuit protection
    if (voltage < 50.0 && current > currentLimit * 2) {
        relay->off();
        faultState = SHORT_CIRCUIT;
        lcd->printLine(0, "⚡ Short Circuit ⚡");
        mqtt->publish("energy/alert", "Short circuit detected, relay OFF");
        return;
    }

    // Energy limit protection
    if (energy > energyLimit) {
        relay->off();
        faultState = ENERGY_EXCEEDED;
        lcd->printLine(0, "⚡ Energy Limit ⚡");
        mqtt->publish("energy/alert", "Energy limit exceeded, relay OFF");
        return;
    }

    faultState = NONE;
}

void Protection::clearFault() {
    faultState = NONE;
    lcd->printLine(0, "Fault cleared");
    mqtt->publish("energy/alert", "Fault cleared, relay can operate");
}

FaultState Protection::getFaultState() {
    return faultState;
}
