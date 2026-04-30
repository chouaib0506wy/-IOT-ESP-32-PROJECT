#ifndef PZEMSENSOR_H
#define PZEMSENSOR_H

#include <PZEM004Tv30.h>

class PZEMSensor {
private:
    HardwareSerial& serial;
    PZEM004Tv30* pzem;
    uint8_t rxPin;
    uint8_t txPin;
public:
    PZEMSensor(HardwareSerial& serial);
    ~PZEMSensor();
    void begin(uint8_t rxPin, uint8_t txPin);
    float getVoltage();
    float getCurrent();
    float getPower();
    float getEnergy();
};
#endif
