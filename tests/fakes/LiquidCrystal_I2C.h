#pragma once
#include <cassert>
#include <string>

class LiquidCrystal_I2C {
    unsigned row = 0, col = 0;
public:
    std::string rows[2] = {std::string(16, ' '), std::string(16, ' ')};
    LiquidCrystal_I2C(int address, int width, int height) {
        assert(address == 0x27 && width == 16 && height == 2);
    }
    void init() {}
    void backlight() {}
    void setCursor(unsigned x, unsigned y) { col = x; row = y; }
    void print(const std::string& value) {
        assert(row < 2 && col + value.size() <= 16);
        rows[row].replace(col, value.size(), value);
        col += value.size();
    }
    void print(unsigned long value) { print(std::to_string(value)); }
};
