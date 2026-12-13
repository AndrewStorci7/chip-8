#pragma once

#include <SDL3/SDL.h>
#include <stdexcept>

struct chip8_SDL 
{

    /// @brief costruttore di default per 
    /// l'istanza degli oggetti che servono a SDL
    chip8_SDL() {
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
            SDL_Log("SDL_Init fallita: %s", SDL_GetError());
            throw std::runtime_error("SDL_Init failed, see logs");
        }
    }

    /// @brief distruttore
    ~chip8_SDL() {
        SDL_Quit();
    }

    /// @brief elimino il costuttore di copia
    /// non voglio altre copie 
    chip8_SDL(const chip8_SDL& other) = delete;

    /// @brief elimino l'operatore di assegnamento
    /// @param other 
    /// @return 
    chip8_SDL& operator=(const chip8_SDL& other) = delete;

}; 