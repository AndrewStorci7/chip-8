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

    /// @brief Preleva il valore dell'indirizzo NNN
    /// @param i 
    /// @return l'indirizzo NNN
    uint16_t fetch_nnn(const uint16_t i);

    /// @brief Preleva l'indice X
    /// @param i 
    /// @return indice X
    uint16_t fetch_x(const uint16_t i);

    /// @brief Preleva l'indice Y
    /// @param i 
    /// @return indice Y
    uint16_t fetch_y(const uint16_t i);

    /// @brief Preleva il valore KK 
    /// @param i 
    /// @return valore KK
    uint16_t fetch_kk(const uint16_t i);

    /// @brief Preleva l'ultimo valore N (U)
    /// @param i 
    /// @return valore U
    uint16_t fetch_u(const uint16_t i);

// public:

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