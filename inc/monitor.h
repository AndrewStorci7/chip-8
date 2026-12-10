/**
 * CHIP-8 Monitor
 */

#pragma once

#define X_PIXELS 32
#define Y_PIXELS 64

class chip8_monitor 
{
private:
    // Pixel dello schermo, uso bool perche' puo'
    // essere o acceso o spento
    bool pixels[Y_PIXELS][X_PIXELS];

public:

    /// @brief pulisce lo schermo
    void clear();

    /// @brief imposta un valore di un pixel
    /// @param val 
    /// @param x 
    /// @param y 
    void setCell(const int x, const int y, bool val);

    /// @brief restituisce il valore di un pixel
    /// @param x 
    /// @param y 
    bool getCell(const int x, const int y);
};
