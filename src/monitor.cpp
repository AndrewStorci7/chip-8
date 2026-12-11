#include "monitor.h"
#include <iostream>


/// @brief costruttore di default
chip8_monitor::chip8_monitor() {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init fallita: %s", SDL_GetError());
        throw std::invalid_argument("SDL_Init failed, see logs");
    }

    pixels = SDL_CreateWindow("chip8", X_PIXELS * 10, Y_PIXELS * 10, SDL_WINDOW_RESIZABLE);
    renderer = SDL_CreateRenderer(pixels, nullptr);

    // imposto come scala di rappresentazione 64x32
    SDL_SetRenderLogicalPresentation(renderer, X_PIXELS, Y_PIXELS, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

    if (!pixels) {
        SDL_Log("Finestra non creata: %s", SDL_GetError());
        throw std::invalid_argument("SDL_CreateWindow failed, see logs");
    }
}


/// @brief pulisce lo schermo
void chip8_monitor::clear() {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            SDL_RenderPoint(renderer, y, x);
            // this->pixels[y][x] = false;
        }
    }
}


/// @brief imposta un valore nella cella
/// @param val 
/// @param x 
/// @param y 
// void chip8_monitor::draw(const int x, const int y, bool val) {
//     if (x > X_PIXELS || x < 0) {
//         throw std::invalid_argument("X is not in the range; minimum value: 0, maximum value: " + X_PIXELS);
//     }

//     if (y > Y_PIXELS || y < 0) {
//         throw std::invalid_argument("Y is not in the range; minimum value: 0, maximum value: " + Y_PIXELS);
//     }

//     this->pixels[y][x] = val;
// }


/// @brief restituisce il valore di un pixel
/// @param x 
chip8_monitor::Row& chip8_monitor::operator[](const int x) {
    if (x > X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range; minimum value: 0, maximum value: " + X_PIXELS);
    }

    return this->pixels[x];
}


/// @brief restituisce la riga X dello schermo
/// non modificabile
/// @param x 
/// @return 
const chip8_monitor::Row& chip8_monitor::operator[](const int x) const {
    if (x > X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range; minimum value: 0, maximum value: " + X_PIXELS);
    }

    return this->pixels[x];
}


/// @brief stampa la matrice dei pixel
void chip8_monitor::print() const {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            std::cout << (this->pixels[y][x] ? "*" : " ");
        }
        std::cout << std::endl;
    }
}