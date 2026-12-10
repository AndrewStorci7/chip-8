/**
 * CHIP-8 - classe che raggruppa la memoria,
 * i registri, lo stack, il monitor, il timer
 */

#pragma once

#include <iostream>
#include <cstdint>
// #include "memory.h"
#include "register.h"
#include "stack.h"
#include "monitor.h"

#define MEM_SIZE 4096

using namespace std;

class chip8
{
private:
    /// @brief memoria RAM da 4KB
    // chip8_memory* mem = new chip8_memory();
    uint8_t mem[MEM_SIZE]; 

    /// @brief registri della CPU
    chip8_register reg;

    /// @brief monitor da 64x32 pixel
    chip8_monitor monitor;

    /// @brief stack
    chip8_stack stack;
public:

    /// @brief costruttore di defualt
    chip8();

    /// @brief distruttore
    // ~chip8();

    /// @brief disegna su schermo
    /// @param stack
    void render();

    /// @brief preleva le istruzioni nelle 2 celle (2 byte)
    /// dai registri ed incrementa il PC di 2 byte
    /// @param reg
    uint16_t fetch();

    /// @brief decodifica l'istruzione ottenuta dal fetch
    /// @param i
    void decode(const uint16_t i);

    /// @brief carica un file binario nell'emulatore,
    /// chiude il file, non effettua alcun controllo
    /// sulla validita' del file binario
    /// @param file
    void load(ifstream &file);

};