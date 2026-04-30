// EEPROMManager.cpp
#include "EEPROMManager.h"

void EEPROMManager::begin(int size) { EEPROM.begin(size); }
void EEPROMManager::saveFloat(int address, float value) { EEPROM.put(address, value); EEPROM.commit(); }
float EEPROMManager::readFloat(int address) { float value; EEPROM.get(address, value); return value; }
void EEPROMManager::saveBool(int address, bool value) { EEPROM.put(address, value); EEPROM.commit(); }
bool EEPROMManager::readBool(int address) { bool value; EEPROM.get(address, value); return value; }
void EEPROMManager::saveInt(int address, int value) { EEPROM.put(address, value); EEPROM.commit(); }
int EEPROMManager::readInt(int address) { int value; EEPROM.get(address, value); return value; }
