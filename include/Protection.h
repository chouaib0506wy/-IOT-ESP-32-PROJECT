#ifndef PROTECTION_H
#define PROTECTION_H

#include <Arduino.h>
#include "Relay.h"
#include "PZEMSensor.h"
#include "LCD.h"
#include "MQTTClient.h"

enum FaultState {
    NONE,
    OVERLOAD,
    SHORT_CIRCUIT,
    ENERGY_EXCEEDED
};

class Protection {
private:
    Relay* relay;
    PZEMSensor* pzem;
    LCDModule* lcd;
    MQTTClient* mqtt;

    float currentLimit;
    float voltageLimit;
    float energyLimit;

    FaultState faultState;

    unsigned long ignoreReadingsUntil = 0;   // Inrush protection

public:
    Protection(Relay* r, PZEMSensor* p, LCDModule* l, MQTTClient* m,
               float cLimit, float vLimit, float eLimit);

    void check();
    void clearFault();
    FaultState getFaultState();

    void turnOnWithInrush();   // Inrush-safe relay ON
};

#endif
