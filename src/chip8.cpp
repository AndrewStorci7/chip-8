#include <fstream>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include "chip8.h"
#include "fetch.h"
#include "config.h"
#include "classic-font.h"

using namespace chip8_fetch;

chip8::chip8() {
    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }

    platform = chip8_config::CHIP8;

    load_font();
}


/// @brief costruttore con piattaforma
chip8::chip8(const int p) {
    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }

    platform = p;

    load_font();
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
            // TODO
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
            throw std::invalid_argument("Unknown opcode");
    }
}


/// @brief disegna su schermo
/// @param stack
void chip8::render() {
    this->monitor.render();
}


// /// @brief funzioen per la gestione dei timer, 
// /// font e memoria
// void chip8::handle_fopcode(const uint16_t x, const uint16_t kk) {

// }


/// @brief preleva le istruzioni nelle 2 celle (2 byte)
/// dai registri ed incrementa il PC di 2 byte
/// @param reg
uint16_t chip8::fetch() {
    auto pc = reg.pc;

    // istruzione
    // con l'istruzione `<< 8` sposto l'indirizzo pc
    // di 8 bit a sinistra e poi con il simbolo `|`
    // lo unisco (sommo) all'indirizzo successivo (pc + 1)
    uint16_t i = (this->mem[pc] << 8 | this->mem[pc + 1]);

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
    uint16_t proc = (i & 0xF000) >> 12;
    
    // printf("proc = 0x%04x\n", proc);

    switch (proc)
    {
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
    case 0x000A: {
        /// imposta il registro I all'indirizzo NNN
        reg.regi = fetch_nnn(i);
        break;
    }
    case 0x000D: {
        /// istruzione per disegnare nelal posione (X, Y)
        /// il valore N (U)
        this->draw(fetch_x(i), fetch_y(i), fetch_u(i));
        break;
    }
    case 0x000F: {
        /// istruzione per la gestione del timer, font
        /// e memoria
        handle_fopcode(i);
        break;
    }
    default: {
        std::stringstream ss;
        ss << "0x" << std::hex << i;
        throw invalid_argument(ss.str() + ": invalid instruction");
    }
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
            throw invalid_argument("out of memory");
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
            throw invalid_argument("out of memory");
        }
        mem[idx++] = c;
    }
}


/// @brief Disegan a schermo
/// @param x indice registro per coordinata X
/// @param y indice registro per coordinata Y
/// @param h altezza dello sprite
void chip8::draw(const uint16_t x, const uint16_t y, const uint16_t h) {
    
    uint16_t regx = reg.V[x];
    uint16_t regy = reg.V[y];
    uint8_t sprite = this->mem[reg.regi];

    // setto VF a 0
    reg.V[0xF] = 0; 
    
    for (int row = 0; row < h; ++row) {
        sprite = this->mem[reg.regi + row];

        for (int col = 0; col < 8; ++col) {
            uint8_t b = (0b00000001 & sprite >> (7 - col));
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

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        
        // eseguo 10 istruzioni per Tick
        for (int i = 0; i < I9N_LIMIT; ++i) {
            i9n = this->fetch();
            this->decode(i9n);
        }

        this->render();

        etime = SDL_GetTicksNS();
        // caso in cui devo attendere
        if ((etime - stime) < TICK) {
            // attendo il tempo rimanente
            SDL_DelayPrecise(TICK - (etime - stime));
        }

        decrease(this->timer);
    }
}