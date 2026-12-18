/**
 * CHIP-8 - classe che raggruppa la memoria,
 * i registri, lo stack, il monitor, il timer
 */

#pragma once

#include <cstdint>
#include <fstream>
#include "register.h"
#include "stack.h"
#include "monitor.h"
#include "timer.h"
#include "sdl_init.h"
#include "audio.h"
#include "keyboard.h"

#define MEM_SIZE        4096    // dimensione della memoria
#define I9N_LIMIT       10      // istruzioni per tick
#define ADR_START_DATA  0x050   // indirizzo di inizio dati
// #define ADR_END_DATA    0x09F   // indirizzo di fine dati
#define ADR_START_CODE  0x200   // indirizzo di inizio istruzioni
#define ADR_END_CODE    0xFFF   // indirizzo di fine istruzioni

using namespace std;

class chip8
{
private:

    /// @brief funzioen per la gestione dei timer, 
    /// font e memoria
    /// @param i
    void handle_fopcode(const uint16_t i);

    /// @brief fnuzione per la gestione degli opcode
    /// che iniziano con 8
    /// @param i
    void handle_8opcode(const uint16_t i);

    /// @brief fnuzione per la gestione degli opcode
    /// che iniziano con E
    /// @param i
    void handle_eopcode(const uint16_t i);

    /// @brief lancia l'eccezione comune a tutte
    /// le funzioni
    /// @param i
    void launch_exc(const uint16_t i);

    chip8_SDL sdl;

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

    /// @brief audio
    chip8_audio audio;

    /// @brief tastiera
    chip8_keyboard keyboard;

    /// @brief controllo DISP. WAIT
    /// per la piattaforma CHIP-8
    bool disp_wait;

    /// @brief denota quale tipo di piattaforma
    /// utilizzare, questo comporta la differente
    /// esecuzione di alcune istruzioni
    int platform;

    /// @brief costruttore di defualt
    chip8();

    /// @brief costruttore con piattaforma
    chip8(const int p);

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
    void load_data(ifstream &file);

    /// @brief carica il font nell'emulatore
    void load_font();

    /// @brief Disegan a schermo
    /// @param x indice registro per coordinata X
    /// @param y indice registro per coordinata Y
    /// @param h altezza dello sprite
    void draw(const uint16_t x, const uint16_t y, const uint16_t h);

    /// @brief Avvia il chip con il monitor
    void start();

};