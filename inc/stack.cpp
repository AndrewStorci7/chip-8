#include "stack.h"
#include <iostream>

// stack push, inserisce l'elemento in ultima posizione.
// la prima posizione disponibile per l'inserimento
// e' dettata da sp (stack pointer)
void chip8_stack::push(uint16_t adr)
{
    if (this->sp == MAX_LEVEL)
    {
        throw new invalid_argument("stack pointer reached the limit: overflow");
    }

    // nella stessa istruzione imposto l'indirizzo
    // ed incremento lo stack pointer
    this->stack[sp++] = adr;
}

// stack pop, preleva l'ultimo elemento dello stack.
// decrementa lo stack pointer
uint16_t chip8_stack::pop()
{
    if (this->sp == 0)
    {
        throw new invalid_argument("stack pointer point at zero");
    }

    uint16_t ret = stack[--sp];
    stack[sp] = 0;

    return ret;
}