#include "keyboard.h"


/// @brief costruttore di default
chip8_keyboard::chip8_keyboard() {
    for (int i = 0; i < KEYS; ++i) {
        keys[i] = false;
    }
}


/// @brief overload dell'operatore [] 
/// @param i 
/// @return 
// bool& chip8_keyboard::operator[](const int i) {
//     if (i >= KEYS || i < 0) {
//         // throw std::invalid_argument("out of bound");
//         bool ret = false; 
//         return ret;
//     }

//     return keys[i];
// }

const bool chip8_keyboard::operator[](const int i) const {
    if (i >= KEYS || i < 0) {
        // throw std::invalid_argument("out of bound");
        return false;
    }

    return keys[i];
}


/// @brief accende il tasto premuto
/// @param scancode 
void chip8_keyboard::key_down(const int scancode) {
    auto key = keys_cmp.find(scancode);

    if (key == keys_cmp.end()) return;

    if (!keys[key->second]) {
        keys[key->second] = true;
    }
}


/// @brief spegne il tasto lasciato
/// @param scancode 
void chip8_keyboard::key_up(const int scancode) {
    auto key = keys_cmp.find(scancode);

    if (key == keys_cmp.end()) return;

    if (keys[key->second]) {
        keys[key->second] = false;
    }
}


/// @brief ritorna il valore dello scancode in base
/// alla posizione passata come parametro
/// @param key chiave della tastiera
/// @return 
// int chip8_keyboard::get_scancode(const int key) const {
//     if (key >= KEYS || key < 0) {
//         throw std::invalid_argument("out of bound");
//     }

//     for (const auto i : keys_cmp) {
//         if (i.first == key) {
//             return i.first;
//         }
//     }
// }