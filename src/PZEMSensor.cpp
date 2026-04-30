#include "PZEMSensor.h"

PZEMSensor::PZEMSensor(HardwareSerial& serial)
    : serial(serial), pzem(nullptr), rxPin(0), txPin(0) {}

PZEMSensor::~PZEMSensor() {
    if (pzem) {
        delete pzem;
        pzem = nullptr;
    }
}

void PZEMSensor::begin(uint8_t rxPin, uint8_t txPin) {
    this->rxPin = rxPin;
    this->txPin = txPin;

    if (pzem) {
        delete pzem;
    }

    pzem = new PZEM004Tv30(serial, rxPin, txPin);
}

float PZEMSensor::getVoltage() { return pzem ? pzem->voltage() : NAN; }
float PZEMSensor::getCurrent() { return pzem ? pzem->current() : NAN; }
float PZEMSensor::getPower()   { return pzem ? pzem->power() : NAN; }
float PZEMSensor::getEnergy()  { return pzem ? pzem->energy() : NAN; }
