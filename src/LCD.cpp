// LCD.cpp
#include "LCD.h"

LCDModule::LCDModule(uint8_t addr, uint8_t cols, uint8_t rows) : lcd(addr, cols, rows) {}
void LCDModule::begin() { lcd.init(); lcd.backlight(); }
void LCDModule::printLine(int row, String text) { lcd.setCursor(0, row); lcd.print(text); }
