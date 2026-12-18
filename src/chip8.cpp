#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <random>
#include "chip8.h"
#include "fetch.h"
#include "config.h"
#include "classic-font.h"

using namespace chip8_fetch;


/// @brief costruttore di default
chip8::chip8() {

    // printf("chip8() constructor\n");

    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }

    platform = chip8_config::CHIP8;
    disp_wait = false;

    load_font();
}


/// @brief costruttore con piattaforma
chip8::chip8(const int p) {

    // printf("chip8(const int): constructor\n");

    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }

    platform = p;

    load_font();
}


/// @brief lancia l'eccezione comune a tutte
/// le funzioni
/// @param i 
void chip8::launch_exc(const uint16_t i) {
    std::stringstream ss;
    ss << "0x" << std::hex << i;
    throw invalid_argument(ss.str() + ": invalid instruction");
}


/// @brief fnuzione per la gestione degli opcode
/// che iniziano con E
/// @param i
void chip8::handle_eopcode(const uint16_t i) {
    uint16_t x = fetch_x(i);

    switch (fetch_kk(i))
    {
    case 0x009E: {
        // salta l'istruzione successiva se il tasto con
        // valore VX e' premuto
        if (keyboard[reg.V[x]]) {
            reg.pc += 2;
        }
        break;
    }
    case 0x00A1: {
        // salta l'istruzione successiva se il tasto con valore VX
        // non e' premuto
        if (!keyboard[reg.V[x]]) {
            reg.pc += 2;
        }
        break;
    } 
    default:
        launch_exc(i);
    }
}


/// @brief fnuzione per la gestione degli opcode
/// che iniziano con 8
void chip8::handle_8opcode(const uint16_t i) {
    uint16_t x = fetch_x(i);
    uint16_t y = fetch_y(i);

    switch (fetch_u(i))
    {
    case 0x0000: {
        // imposta VX = VY
        reg.V[x] = reg.V[y];
        break;
    }
    case 0x0001: {
        // imposta VX = VX OR VY
        reg.V[x] |= reg.V[y];

        if (platform == chip8_config::CHIP8) {
            reg.V[0xF] = 0;
        }
        break;
    }
    case 0x0002: {
        // imposta VX = VX AND VY
        reg.V[x] &= reg.V[y];
        
        if (platform == chip8_config::CHIP8) {
            reg.V[0xF] = 0;
        }
        break;
    }
    case 0x0003: {
        // imposta VX = VX XOR VY
        reg.V[x] ^= reg.V[y];
        
        if (platform == chip8_config::CHIP8) {
            reg.V[0xF] = 0;
        }
        break;
    }
    case 0x0004: {
        // somma VX + VY in VX; 
        // imposta VF = 1 se c'è riporto (> 255), 
        // altrimenti 0.
        uint16_t sum = reg.V[x] + reg.V[y];
        reg.V[x] = sum;
        reg.V[0xF] = sum > 255 ? 1 : 0;
        break;
    }
    case 0x0005: {
        // imposta Vx = Vx - Vy; 
        // VF = 1 se Vx >= Vy (nessun prestito), 
        // altrimenti 0.
        uint16_t sub = reg.V[x] - reg.V[y];
        auto flag = reg.V[x] >= reg.V[y] ? 1 : 0;
        reg.V[x] = sub;
        reg.V[0xF] = flag;
        break;
    }
    case 0x0006: {
        // sposta VX a destra di 1 bit (VX >> 1); 
        // VF riceve il bit meno significativo uscente.
        uint16_t last_bit = reg.V[x] & 0b00000001;
        
        if (platform == chip8_config::CHIP8) {
            #ifdef DEBUG
                printf("[DEBUG] instruction: %04X\n", i);
            #endif

            last_bit = reg.V[y] & 0b00000001;
            reg.V[y] >>= 1;
            reg.V[x] = reg.V[y];    
        } else {
            reg.V[x] >>= 1;
        }
        
        reg.V[0xF] = last_bit;
        break;
    }
    case 0x0007: {
        // imposta Vx = Vy - Vx; VF = 1 se Vy >= Vx, 
        // altrimenti 0.
        uint16_t sub = reg.V[y] - reg.V[x];
        auto flag = reg.V[y] >= reg.V[x] ? 1 : 0;
        reg.V[x] = sub;
        reg.V[0xF] = flag;
        break;
    }
    case 0x000E: {
        // sposta Vx a sinistra di 1 bit (Vx << 1); 
        // VF riceve il bit più significativo uscente.
        uint16_t last_bit = (reg.V[x] & 0b10000000) >> 7;

        if (platform == chip8_config::CHIP8) {
            #ifdef DEBUG
                printf("[DEBUG] instruction: %04X\n", i);
            #endif

            last_bit = (reg.V[y] & 0b10000000) >> 7;
            reg.V[y] <<= 1;
            reg.V[x] = reg.V[y];
        } else {
            reg.V[x] <<= 1;
        }

        reg.V[0xF] = last_bit;
        break;
    }
    default:
        launch_exc(i);
    }
}


/// @brief funzioen per la gestione dei timer, 
/// font e memoria
void chip8::handle_fopcode(const uint16_t i) {
    uint16_t x = fetch_x(i);
    uint16_t kk = fetch_kk(i);

    switch (kk) 
    {
        case 0x0007: {
            /// imposta il valore del timer delay in VX
            reg.V[x] = timer.delay;
            break;
        }
        case 0x000A: {
            /// attende la pressione di un tasto
            for (int k = 0; k < KEYS; ++k) {
                if (keyboard[k]) {
                    reg.V[x] = k;
                    return;
                }
            }

            reg.pc -= 2;
            break;
        }
        case 0x0015: {
            /// imposta il delay timer a VX
            timer.delay = reg.V[x];
            break;
        }
        case 0x0018: {
            /// imposta il sound timer a VX
            timer.sound = reg.V[x];
            break;
        }
        case 0x001E: {
            /// imposta I a I + VX
            reg.regi += reg.V[fetch_x(i)];
            break;
        }
        case 0x0029: {
            /// imposta I all'indirizzo dello sprite 
            /// del carattere esadecimale in VX
            auto v = reg.V[fetch_x(i)];
            auto adr = ((v & 0x0F) * 5) + ADR_START_DATA; 
            reg.regi = adr;
            break;
        }
        case 0x0033: {
            /// salva in memoria da I, I+1 e I+2 
            /// le cifre decimali (centinaia, decine, unità) di VX.
            uint8_t val = reg.V[x];
            uint8_t hund = val / 100;
            uint8_t tens = (val / 10) % 10;
            uint8_t ones = val % 10;
            
            mem[reg.regi] = hund;
            mem[reg.regi + 1] = tens;
            mem[reg.regi + 2] = ones;

            break;
        }
        case 0x0055: {
            /// copio in memoria i registri da V0 a VX
            /// in memoria, partendo da I
            uint16_t tmp = reg.regi;
            for (uint16_t i = 0; i <= x; ++i) {
                mem[tmp] = reg.V[i];
                ++tmp;
            }

            if (platform == chip8_config::CHIP8) {
                reg.regi = tmp;
            }

            break;
        }
        case 0x0065: {
            /// legge dalla memoria a partire da I
            /// e riempie i registri V0 a VX
            uint16_t tmp = reg.regi;
            for (uint16_t i = 0; i <= x; ++i) {
                reg.V[i] = mem[tmp];
                ++tmp;
            }

            if (platform == chip8_config::CHIP8) {
                reg.regi = tmp;
            }

            break;
        }
        default:
            launch_exc(i);
    }
}


/// @brief disegna su schermo
/// @param stack
void chip8::render() {
    monitor.render();
}


/// @brief preleva le istruzioni nelle 2 celle (2 byte)
/// dai registri ed incrementa il PC di 2 byte
/// @param reg
uint16_t chip8::fetch() {
    auto pc = reg.pc;

    // istruzione
    // con l'istruzione `<< 8` sposto l'indirizzo pc
    // di 8 bit a sinistra e poi con il simbolo `|`
    // lo unisco (sommo) all'indirizzo successivo (pc + 1)
    uint16_t i = (mem[pc] << 8 | mem[pc + 1]);

    // incremento il PC di 2 indirizzi
    reg.pc += 2;

    return i;
}


/// @brief decodifica l'istruzione ottenuta dal fetch
/// @param i
void chip8::decode(const uint16_t i) {
    // controllo prima i casi speciali
    switch (i)
    {
    case 0x00EE: {
        // RET - ritorna una subroutine
        auto ret = stack.pop();
        reg.pc = ret;
        return;
    }
    case 0x00E0: {
        // CLS - pulisce lo schermo
        monitor.clear();
        return;
    }
    }

    // estraggo la procedura
    switch ((i & 0xF000) >> 12)
    {

/* Controllo di flusso e subroutine */
    case 0x0000: {
        /// chiama una subroutine all'indirizzo NNN
        // TODO
        break;
    }
    case 0x0001: {
        /// salta all'indirizzo NNN
        reg.pc = fetch_nnn(i);
        break;
    }
    case 0x0002: {
        /// CALL - richiama una funzione e salva
        /// l'indirizzo di ritorno nello stack
        stack.push(reg.pc);
        // TODO: execute
        reg.pc = fetch_nnn(i);
        break;
    }
    case 0x000B: {
        /// salta all'indirizzo NNN + V0
        if (platform == chip8_config::CHIP8) {
            reg.pc = fetch_nnn(i) + reg.V[0];
        } else {
            auto x = fetch_x(i);
            reg.pc = fetch_nnn(i) + reg.V[x];
        }
        break;
    }
/* Fine Controllo di flusso e subroutine */

/* Salti condizionali */
    case 0x0003: {
        /// salta l'istruzione successiva se VX == KK
        if (reg.V[fetch_x(i)] == fetch_kk(i)) {
            reg.pc += 2;
        }
        break;
    }
    case 0x0004: {
        /// salta all'istruzione successiva se VX != KK
        if (reg.V[fetch_x(i)] != fetch_kk(i)) {
            reg.pc += 2;
        }
        break;
    }
    case 0x0005: {
        /// salata ll'istruzione successiva se VX == VY
        if (reg.V[fetch_x(i)] == reg.V[fetch_y(i)]) {
            reg.pc += 2;
        }
        break;
    }
    case 0x0009: {
        /// salta all'istruzione successiva se VX != VY
        if (reg.V[fetch_x(i)] != reg.V[fetch_y(i)]) {
            reg.pc += 2;
        }
        break;
    }
/* Fine Salti condizionali */

/* Caricamento, matemtica e logica */
    case 0x0006: {
        /// caricamento nel registro X il valore KK
        reg.V[fetch_x(i)] = fetch_kk(i); 
        break;
    }
    case 0x0007: {
        /// incrementa il registro VX di KK
        reg.V[fetch_x(i)] += fetch_kk(i);
        break;
    }
    case 0x0008: {
        /// istruzione per operazioni aritmetiche
        /// logiche e di caricamento
        handle_8opcode(i);
        break;
    }
    case 0x000A: {
        /// imposta il registro I all'indirizzo NNN
        reg.regi = fetch_nnn(i);
        break;
    }
    case 0x000C: {
        /// imposta un valore casuale
        uint16_t x = fetch_x(i);
        reg.V[x] = (rand() % 256) & fetch_kk(i);
        break;
    }
/* Fine Caricamento, matemtica e logica */

/* Grafica e Input */
    case 0x000D: {
        /// istruzione per disegnare nelal posione (X, Y)
        /// il valore N (U)
        disp_wait = platform == chip8_config::CHIP8 ? true : false;
        draw(fetch_x(i), fetch_y(i), fetch_u(i));
        break;
    }
    case 0x000E: {
        /// gestione tastiera
        handle_eopcode(i);
        break;
    }
/* Fine Grafica e Input */

/* Timer, Font e Memoria */
    case 0x000F: {
        /// istruzione per la gestione del timer, font
        /// e memoria
        handle_fopcode(i);
        break;
    }
/* Fine Timer, Font e Memoria */

    default: 
        launch_exc(i);
    }
}


/// @brief carica un file binario nell'emulatore,
/// chiude il file
/// @param file
void chip8::load_data(ifstream &file) {
    unsigned char buffer;
    auto idx = ADR_START_CODE;

    while (file.read((char *)&buffer, 1)) {
        if (idx > ADR_END_CODE) {
            throw runtime_error("out of memory");
        }
        mem[idx++] = (uint8_t)buffer;
    }

    file.close();
}


/// @brief carica il font nell'emulatore
void chip8::load_font() {
    auto idx = ADR_START_DATA;
    
    for (const uint8_t c : ch8_font::font) {
        if (idx >= ADR_START_CODE) {
            throw runtime_error("out of memory");
        }
        mem[idx++] = c;
    }
}


/// @brief Disegan a schermo
/// @param x indice registro per coordinata X
/// @param y indice registro per coordinata Y
/// @param h altezza dello sprite
void chip8::draw(const uint16_t x, const uint16_t y, const uint16_t h) {
    
    uint16_t regx = reg.V[x] & (X_PIXELS - 1);
    uint16_t regy = reg.V[y] & (Y_PIXELS - 1);
    uint8_t sprite = mem[reg.regi];

    // setto VF a 0
    reg.V[0xF] = 0; 
    
    for (int row = 0; row < h; ++row) {
        sprite = mem[reg.regi + row];

        for (int col = 0; col < 8; ++col) {
            uint8_t b = (0b00000001 & sprite >> (7 - col));

            if (regy + row >= Y_PIXELS || regx + col >= X_PIXELS) {
                break;
            }

            auto tmp = monitor[regy + row][regx + col];
            monitor[regy + row][regx + col] ^= b; 
            
            // controllo per collisione
            if (tmp && !monitor[regy + row][regx + col]) {
                reg.V[0xF] = true; // collisionbe avvenuta
            }
        }
    }
}


/// @brief Avvia il chip con il monitor
void chip8::start() {

    bool running = true;
    uint16_t i9n;
    uint64_t stime, etime;
    SDL_Event event;

    while (running) {
        stime = SDL_GetTicksNS();
        disp_wait = false;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                keyboard.key_down(event.key.scancode);
            } else if (event.type == SDL_EVENT_KEY_UP) {
                keyboard.key_up(event.key.scancode);
            }
        }
        
        // eseguo 10 istruzioni per Tick
        for (int i = 0; i < I9N_LIMIT; ++i) {
            i9n = fetch();
            decode(i9n);

            if (disp_wait) break;
        }

        render();

        etime = SDL_GetTicksNS();
        // caso in cui devo attendere
        if ((etime - stime) < TICK) {
            // attendo il tempo rimanente
            SDL_DelayPrecise(TICK - (etime - stime));
        }

        decrease(timer);

        // serve per attivare il suono
        audio.flag = timer.sound > 0 ? 1 : 0;
    }
}