#pragma once

namespace chip8_config {
    
    enum PLATFORMS {
        CHIP8,
        SUPER_CHIP,
        XO_CHIP
    };

    /// @brief imposta gli argomenti
    /// @param argc 
    /// @param argv 
    int pars_args(int argc, char* argv[]);

    /// @brief imposta la piattaforma CHIP-8 o SUPER-CHIP
    /// @version 1.0    al momento serve solo per modificare
    ///                 il comportamento di FX65 e FX55
    /// @param arg  argomento passato al programma
    // int use_platform(const char* arg);

};
