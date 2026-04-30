#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

class Relay {
private:
    int pin;
    bool state;

public:
    Relay(int relayPin);
    void begin();
    void on();
    void off();
    bool getState();
};

#endif
