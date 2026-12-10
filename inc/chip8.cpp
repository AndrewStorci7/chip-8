#include <fstream>
#include "chip8.h"

chip8::chip8() {
    for (int i = 0; i < MEM_SIZE; ++i) {
        mem[i] = 0;
    }
     
    // reg = new chip8_register();
    // monitor = new chip8_monitor();
    // stack = new chip8_stack();
}

// chip8::~chip8() {
//     delete reg;
//     delete monitor;
//     delete stack;
// }

/// @brief disegna su schermo
/// @param stack
void chip8::render()
{
    /// TODO
}

/// @brief preleva le istruzioni nelle 2 celle (2 byte)
/// dai registri ed incrementa il PC di 2 byte
/// @param reg
uint16_t chip8::fetch()
{
    auto pc = reg.pc;

    // istruzione
    // con l'istruzione `<< 8` sposto l'indirizzo pc
    // di 8 bit a sinistra e poi con il simbolo `|`
    // lo unisco (sommo) all'indirizzo successivo (pc + 1)
    uint16_t i = (this->mem[pc] << 8 | this->mem[pc + 1]);
    
    // printf("istruzione( mem[pc] << 8 | mem[pc + 1] = %04x, mem[pc] << 8 = %04x, mem[pc + 1] = %04x)\n", i, this->mem[pc] << 8, this->mem[pc + 1]);

    reg.pc += 2;

    return i;
}

/// @brief decodifica l'istruzione ottenuta dal fetch
/// @param i
void chip8::decode(const uint16_t i)
{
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
        uint16_t nnn = (i & 0x0FFF);
        reg.pc = nnn;
        break;
    }
    case 0x0002: {
        /// CALL - richiama una funzione e salva
        /// l'indirizzo di ritorno nello stack
        uint16_t nnn = (i & 0x0FFF);
        stack.push(reg.pc);
        // TODO: execute
        reg.pc = nnn;
        break;
    }
    case 0x0006: {
        /// caricamento nel registro X il valore KK
        uint16_t x = (i & 0x0F00) >> 8;
        uint16_t kk = (i & 0x00FF);
        reg.V[x] = kk; 
        
        break;
    }
    case 0x0007: {
        /// incrementa il registro VX di KK
        uint16_t x = (i & 0x0F00) >> 8;
        uint16_t kk = (i & 0x00FF);
        reg.V[x] += kk;
        break;
    }
    case 0x000A: {
        /// imposta il registro I all'indirizzo NNN
        uint16_t nnn = (i & 0x0FFF);
        reg.regi = nnn;
        break;
    }
    case 0x000D: {
        /// istruzione per disegnare nelal posione (X, Y)
        /// il valore N
        uint16_t x = (1 & 0x0F00) >> 8;
        uint16_t y = (1 & 0x00F0) >> 4;
        uint16_t n = (1 & 0x000F);
        monitor.setCell(x, y, n);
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
void chip8::load(ifstream &file)
{
    unsigned char buffer;
    auto idx = 0x200;
    while (file.read((char *)&buffer, 1))
    {
        this->mem[idx++] = (uint8_t)buffer;
    }

    file.close();
}