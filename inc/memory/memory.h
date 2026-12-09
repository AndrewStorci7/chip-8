/**
 * Header della memoria a 4kb:
 * Indirizzi da 0x000 a 0xFFF; I programmi si
 * caricano dall'indirzzo 0x200
 */

#pragma once

#include <cstdint>

struct chip8_memory {
    
    // memoria effettiva da 4KB
    std::uint8_t mem[4096];

};

chip8_memory* init_memory();