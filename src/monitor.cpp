#include "monitor.h"
#include <iostream>
#include <cstdio>


/// @brief costruttore di default
chip8_monitor::chip8_monitor() {

    clear();

    window = SDL_CreateWindow("chip8", X_PIXELS * SCALE, Y_PIXELS * SCALE, SDL_WINDOW_RESIZABLE);
    
    if (!window) {
        SDL_Log("Finestra not created: %s", SDL_GetError());
        throw std::runtime_error("SDL_CreateWindow failed, see logs");
    }
    
    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer) {
        SDL_Log("Renderer not created: %s", SDL_GetError());
        throw std::runtime_error("SDL_CreateRenderer failed, see logs");
    }

    // imposto come scala di rappresentazione 64x32
    SDL_SetRenderLogicalPresentation(renderer, X_PIXELS, Y_PIXELS, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

}


/// @brief distruttore
chip8_monitor::~chip8_monitor() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}


/// @brief pulisce lo schermo
void chip8_monitor::clear() {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            pixels[y][x] = false; 
        }
    }
}


/// @brief restituisce il valore di un pixel
/// @param x 
chip8_monitor::Row& chip8_monitor::operator[](const int x) {
    if (x >= X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range");
    }

    return pixels[x];
}


/// @brief restituisce la riga X dello schermo
/// non modificabile
/// @param x 
/// @return 
const chip8_monitor::Row& chip8_monitor::operator[](const int x) const {
    if (x >= X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range");
    }

    return pixels[x];
}


/// @brief stampa la matrice dei pixel
void chip8_monitor::print() const {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            std::cout << (pixels[y][x] ? "*" : " ");
        }
        std::cout << std::endl;
    }
}


/// @brief 
/// @param pixel 
void chip8_monitor::draw_pixel(const int x, const int y) {

    // singolo pixel
    SDL_FRect pixel = {
        (float) x,
        (float) y,
        (float) 1,
        (float) 1
    };

    if (pixels[y][x]) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    }

    SDL_RenderFillRect(renderer, &pixel);
}


/// @brief Renderizza lo schermo
void chip8_monitor::render() {

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            draw_pixel(x, y);
        }
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
}