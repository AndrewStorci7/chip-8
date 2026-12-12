/**
 * CHIP-8 - funzioni di execute
 */

#pragma once

#include <cstdint>

namespace chip8_fetch
{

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

} // namespace chip8_exe
