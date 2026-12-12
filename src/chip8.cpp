#include <fstream>
#include "chip8.h"


chip8::chip8() {
    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }
}


/// @brief Preleva il valore dell'indirizzo NNN
/// @param i 
/// @return l'indirizzo NNN
uint16_t chip8::fetch_nnn(const uint16_t i) {
    return (i & 0x0FFF);
}


/// @brief Preleva l'indice X
/// @param i 
/// @return indice X
uint16_t chip8::fetch_x(const uint16_t i) {
    return (i & 0x0F00) >> 8;
}


/// @brief Preleva l'indice Y
/// @param i 
/// @return indice Y
uint16_t chip8::fetch_y(const uint16_t i) {
    return (i & 0x00F0) >> 4;
}


/// @brief Preleva il valore KK 
/// @param i 
/// @return valore KK
uint16_t chip8::fetch_kk(const uint16_t i) {
    return (i & 0x00FF);
}


/// @brief Preleva l'ultimo valore N (U)
/// @param i 
/// @return valore U
uint16_t chip8::fetch_u(const uint16_t i) {
    return (i & 0x000F);
}


/// @brief disegna su schermo
/// @param stack
void chip8::render() {
    this->monitor.render();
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
        reg.pc = this->fetch_nnn(i);
        break;
    }
    case 0x0002: {
        /// CALL - richiama una funzione e salva
        /// l'indirizzo di ritorno nello stack
        stack.push(reg.pc);
        // TODO: execute
        reg.pc = this->fetch_nnn(i);
        break;
    }
    case 0x0006: {
        /// caricamento nel registro X il valore KK
        reg.V[this->fetch_x(i)] = this->fetch_kk(i); 
        break;
    }
    case 0x0007: {
        /// incrementa il registro VX di KK
        reg.V[this->fetch_x(i)] += this->fetch_kk(i);
        break;
    }
    case 0x000A: {
        /// imposta il registro I all'indirizzo NNN
        reg.regi = this->fetch_nnn(i);
        break;
    }
    case 0x000D: {
        /// istruzione per disegnare nelal posione (X, Y)
        /// il valore N (U)
        this->draw(this->fetch_x(i), this->fetch_y(i), this->fetch_u(i));
        break;
    }
    default:
        throw invalid_argument("invalid instruction");
    }
}


/// @brief carica un file binario nell'emulatore,
/// chiude il file, non effettua alcun controllo
/// sulla validita' del file binario
/// @param file
void chip8::load(ifstream &file) {
    unsigned char buffer;
    auto idx = 0x200;
    while (file.read((char *)&buffer, 1))
    {
        this->mem[idx++] = (uint8_t)buffer;
    }

    file.close();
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
            SDL_DelayPrecise(etime - stime);
        }

        decrease(this->timer);
    }
}