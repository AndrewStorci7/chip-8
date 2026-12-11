#include "monitor.h"
#include <iostream>


/// @brief costruttore di default
chip8_monitor::chip8_monitor() {

    this->clear();

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init fallita: %s", SDL_GetError());
        throw std::invalid_argument("SDL_Init failed, see logs");
    }

    window = SDL_CreateWindow("chip8", X_PIXELS * SCALE, Y_PIXELS * SCALE, SDL_WINDOW_RESIZABLE);
    renderer = SDL_CreateRenderer(window, nullptr);

    // imposto come scala di rappresentazione 64x32
    SDL_SetRenderLogicalPresentation(renderer, X_PIXELS, Y_PIXELS, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

    if (!window) {
        SDL_Log("Finestra non creata: %s", SDL_GetError());
        throw std::invalid_argument("SDL_CreateWindow failed, see logs");
    }
}


/// @brief distruttore
chip8_monitor::~chip8_monitor() {
    SDL_DestroyRenderer(this->renderer);
    SDL_DestroyWindow(this->window);
    SDL_Quit();
}


/// @brief pulisce lo schermo
void chip8_monitor::clear() {
    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            // SDL_RenderPoint(renderer, y, x);
            this->pixels[y][x] = false; 
        }
    }
}


/// @brief restituisce il valore di un pixel
/// @param x 
chip8_monitor::Row& chip8_monitor::operator[](const int x) {
    if (x >= X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range");
    }

    return this->pixels[x];
}


/// @brief restituisce la riga X dello schermo
/// non modificabile
/// @param x 
/// @return 
const chip8_monitor::Row& chip8_monitor::operator[](const int x) const {
    if (x >= X_PIXELS || x < 0) {
        throw std::invalid_argument("X is not in the range");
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

    if (this->pixels[y][x]) {
        SDL_SetRenderDrawColor(this->renderer, 255, 255, 255, 255);
    } else {
        SDL_SetRenderDrawColor(this->renderer, 0, 0, 0, 255);
    }

    SDL_RenderFillRect(this->renderer, &pixel);
}


/// @brief Renderizza lo schermo
void chip8_monitor::render() {

    SDL_SetRenderDrawColor(this->renderer, 0, 0, 0, 255);
    SDL_RenderClear(this->renderer);

    for (int y = 0; y < Y_PIXELS; ++y) {
        for (int x = 0; x < X_PIXELS; ++x) {
            this->draw_pixel(x, y);
        }
    }

    SDL_RenderPresent(this->renderer);
    SDL_Delay(16);
}