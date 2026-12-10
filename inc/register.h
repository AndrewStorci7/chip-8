/**
 * CHIP-8 Registri della CPU
 * 16 registri da 8bit; da V0 a VF
 * VF viene spesso usato per le flag
 * I per gli indirizzi di memoria
 */

#pragma once

#include <cstdint>

#define REGISTER_SIZE 16

using namespace std;

class chip8_register 
{
public:
    // 16 registri da 8bit
    uint8_t V[REGISTER_SIZE];

    // PC - Program Counter
    // l'istruzione corrente
    uint16_t pc = 0x200;

    // registro I da 16 bit
    uint16_t regi = 0x000;

    /// @brief construttore
    chip8_register();

    /// @brief distruttore
    // ~chip8_register();

};
