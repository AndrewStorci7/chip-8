/**
 * Header della memoria a 4kb:
 * Indirizzi da 0x000 a 0xFFF; I programmi si
 * caricano dall'indirzzo 0x200
 */

#pragma once

#include <fstream>
#include <cstdint>
#include "stack.h"
#include "register.h"

#define MEM_SIZE 4096 // 4 KB

using namespace std;

class chip8_memory
{
private:
    // memoria effettiva da 4KB
    uint8_t mem[MEM_SIZE];

public:
    chip8_memory();

    /// @brief disegna su schermo
    /// @param stack
    void render(chip8_stack &stack);

    /// @brief preleva le istruzioni nelle 2 celle (2 byte)
    /// dai registri ed incrementa il PC di 2 byte
    /// @param reg
    void fetch(chip8_register &reg);

    /// @brief carica un file binario nell'emulatore
    /// @param file 
    void load(ifstream &file);

    /// @brief decodifica l'istruzione ottenuta dal fetch
    /// @param i
    void decode(const uint16_t i);

    void execute();
};