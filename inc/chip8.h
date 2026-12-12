/**
 * CHIP-8 - classe che raggruppa la memoria,
 * i registri, lo stack, il monitor, il timer
 */

#pragma once

#include <iostream>
#include <cstdint>
#include "register.h"
#include "stack.h"
#include "monitor.h"
#include "timer.h"

#define MEM_SIZE 4096   // dimensione della memoria
#define I9N_LIMIT 10    // istruzioni per tick

using namespace std;

class chip8
{
private:

    /// @brief funzioen per la gestione dei timer, 
    /// font e memoria
    void handle_fopcode(const uint16_t i);

public:
    /// @brief memoria RAM da 4KB
    uint8_t mem[MEM_SIZE]; 

    /// @brief registri della CPU
    chip8_register reg;

    /// @brief monitor da 64x32 pixel
    chip8_monitor monitor;

    /// @brief stack
    chip8_stack stack;

    /// @brief timer
    chip8_timer timer;

    /// @brief costruttore di defualt
    chip8();

    /// @brief distruttore
    // ~chip8();

    /// @brief disegna su schermo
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

    /// @brief Disegan a schermo
    /// @param x indice registro per coordinata X
    /// @param y indice registro per coordinata Y
    /// @param h altezza dello sprite
    void draw(const uint16_t x, const uint16_t y, const uint16_t h);

    /// @brief Avvia il chip con il monitor
    void start();

};