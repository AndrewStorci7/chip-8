/**
 * CHIP-8 Monitor
 */

#pragma once

#include <SDL3/SDL.h>

#define X_PIXELS 64
#define Y_PIXELS 32

class chip8_monitor 
{
private:
    // Pixel dello schermo, uso bool perche' puo'
    // essere o acceso o spento
    SDL_Window* pixels;
    SDL_Renderer* renderer;

public:

    using Row = bool[X_PIXELS];

    /// @brief costruttore di defualt
    chip8_monitor();

    /// @brief pulisce lo schermo
    void clear();

    /// @brief imposta un valore di un pixel
    /// @param val 
    /// @param x 
    /// @param y 
    void setCell(const int x, const int y, bool val);

    /// @brief restituisce la riga X dello schermo
    /// @param x 
    /// @return riga da da 64 bit
    Row& operator[](const int x);

    /// @brief restituisce la riga X dello schermo
    /// non modificabile
    /// @param x
    /// @return riga da 64 bit costante
    const Row& operator[](const int x) const;

    /// @brief stampa la matrice dei pixel
    void print() const;

};
