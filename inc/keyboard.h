/**
 * CHIP-8 - Tastiera
 */

#pragma once

#include <SDL3/SDL_keyboard.h>
#include <map>
#include <cstdint>

#define KEYS 16 // tasti della tastiera

class chip8_keyboard
{
private:

    const std::map<int, uint8_t> keys_cmp = {
        { SDL_SCANCODE_1, 0x1 }, { SDL_SCANCODE_2, 0x2 }, { SDL_SCANCODE_3, 0x3 }, { SDL_SCANCODE_4, 0xC },
        { SDL_SCANCODE_Q, 0x4 }, { SDL_SCANCODE_W, 0x5 }, { SDL_SCANCODE_E, 0x6 }, { SDL_SCANCODE_R, 0xD },
        { SDL_SCANCODE_A, 0x7 }, { SDL_SCANCODE_S, 0x8 }, { SDL_SCANCODE_D, 0x9 }, { SDL_SCANCODE_F, 0xE },
        { SDL_SCANCODE_Z, 0xA }, { SDL_SCANCODE_X, 0x0 }, { SDL_SCANCODE_C, 0xB }, { SDL_SCANCODE_V, 0xF }
    };

public:

    /// @brief tasti della tastiera
    bool keys[KEYS];

    /// @brief costruttore di default
    chip8_keyboard();

    /// @brief overload dell'operatore [] 
    /// @param i 
    /// @return 
    // bool& operator[](const int i); 
    const bool operator[](const int i) const;

    /// @brief accende il tasto premuto
    /// @param scancode 
    void key_down(const int scancode);

    /// @brief spegne il tasto lasciato
    /// @param scancode 
    void key_up(const int scancode);

    /// @brief ritorna il valore dello scancode in base
    /// alla posizione passata come parametro
    /// @param key chiave della tastiera
    /// @return 
    // int get_scancode(const int key) const; 
    
};