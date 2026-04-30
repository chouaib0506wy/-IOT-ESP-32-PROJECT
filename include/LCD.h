// LCD.h
#ifndef LCD_H
#define LCD_H

#include <LiquidCrystal_I2C.h>

class LCDModule {
private:
    LiquidCrystal_I2C lcd;

public:
    LCDModule(uint8_t addr, uint8_t cols, uint8_t rows);
    void begin();
    void printLine(int row, String text);
};

#endif
