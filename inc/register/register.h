/**
 * CHIP-8 Registri della CPU
 * 16 registri da 8bit; da V0 a VF
 * VF viene spesso usato per le flag
 * I per gli indirizzi di memoria
 */

#pragma once

#include <cstdint>

struct chip8_register {
    
    // 16 registri da 8bit
    std::uint8_t V[16];

    // PC - Program Counter
    // l'istruzione corrente
    std::uint16_t pc;

    // registro I da 16 bit
    std::uint16_t regi;
};

chip8_register* init_register();
