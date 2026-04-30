// EEPROMManager.h
#ifndef EEPROMMANAGER_H
#define EEPROMMANAGER_H

#include <EEPROM.h>

class EEPROMManager {
public:
    void begin(int size);
    void saveFloat(int address, float value);
    float readFloat(int address);
    void saveBool(int address, bool value);
    bool readBool(int address);
    void saveInt(int address, int value);
    int readInt(int address);
};

#endif
