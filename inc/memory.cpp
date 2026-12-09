#include "memory.h"
#include <iostream>

chip8_memory::chip8_memory()
{
    for (int i = 0; i < MEM_SIZE; ++i)
    {
        mem[i] = 0;
    }
}

/// @brief disegna su schermo
/// @param stack
void chip8_memory::render(chip8_stack &stack)
{
    /// TODO
}

/// @brief preleva le istruzioni nelle 2 celle (2 byte)
/// dai registri ed incrementa il PC di 2 byte
/// @param reg
void chip8_memory::fetch(chip8_register &reg)
{
    auto pc = reg.pc;

    // istruzione
    // con l'istruzione `<< 8` sposto l'indirizzo pc
    // di 8 bit a sinistra e poi con il simbolo `|`
    // lo unisco (sommo) all'indirizzo successivo (pc + 1)
    uint16_t i = (this->mem[pc] << 8 | this->mem[pc + 1]);
    
    printf("istruzione( mem[pc] << 8 | mem[pc + 1] = %04x, mem[pc] << 8 = %04x, mem[pc + 1] = %04x)\n", i, this->mem[pc] << 8, this->mem[pc + 1]);

    reg.pc += 2;
}

/// @brief decodifica l'istruzione ottenuta dal fetch
/// @param i
void chip8_memory::decode(const uint16_t i)
{
    /// TODO
}

/// @brief carica un file binario nell'emulatore,
/// chiude il file, non effettua alcun controllo
/// sulla validita' del file binario
/// @param file
void chip8_memory::load(ifstream &file)
{
    unsigned char buffer;
    auto idx = 0x200;
    while (file.read((char *)&buffer, 1))
    {
        this->mem[idx++] = (uint8_t)buffer;
    }

    file.close();
}