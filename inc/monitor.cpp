#include "monitor.h"
#include <iostream>

/// @brief pulisce lo schermo
void chip8_monitor::clear() {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            this->pixels[y][x] = 0;
        }
    }
}

/// @brief imposta un valore nella cella
/// @param val 
/// @param x 
/// @param y 
void chip8_monitor::setCell(const int x, const int y, bool val) {
    if (x > X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range; minimum value: 0, maximum value: " + X_PIXELS);
    }

    if (y > Y_PIXELS || y < 0) {
        throw std::invalid_argument("Y is not in the range; minimum value: 0, maximum value: " + Y_PIXELS);
    }

    this->pixels[y][x] = val;
}

/// @brief restituisce il valore di un pixel
/// @param x 
/// @param y 
bool chip8_monitor::getCell(const int x, const int y) {
    if (x > X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range; minimum value: 0, maximum value: " + X_PIXELS);
    }

    if (y > Y_PIXELS || y < 0) {
        throw std::invalid_argument("Y is not in the range; minimum value: 0, maximum value: " + Y_PIXELS);
    }

    return this->pixels[y][x];
}