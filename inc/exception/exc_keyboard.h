/**
 * CHIP-8 - Eccezione per la tastiera
 */

#pragma once

#include <string>
#include <stdexcept>

class chip8_keyboard_exc : public std::runtime_error
{
public:
    
    explicit chip8_keyboard_exc(const std::string& msg)
        : std::runtime_error("Keyboard exception: " + msg) {}
};