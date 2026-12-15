#include "config.h"
#include <string>
#include <iostream>
#include <stdexcept>
#include <cstdlib>

namespace chip8_config {

    int pars_args(int argc, char* argv[]) {
        if (argc < 2) {
            std::cerr << "Usage: chip.exe <FILE.ch8> [OPTIONS]" << std::endl;
            std::cerr << "\nOPTIONS:" << std::endl;
            std::cerr << "\t--platform | -p\t[\"chip8\" | \"super-chip\"]" << std::endl;
            exit(1);
        }
        
        if (argv[1] == nullptr) {
            std::cerr << "File not valid" << std::endl;
            exit(1);
        }

        std::string fname = argv[1];
        std::string ext = fname.size() > 3 ? fname.substr(fname.size() - 3) : "";

        if (ext != "ch8") {
            std::cerr << "File not valid" << std::endl;
            exit(1);
        }

        int platform = CHIP8;

        std::string flag, val;
        for (int i = 2; i < argc; ++i) {
            flag = argv[i];

            if (flag == "--platform" || flag == "-p") {
                if (argv[i + 1] == nullptr) {
                    throw std::invalid_argument("argument --platform or -p not valid\npossible values: [\"chip8\", \"super-chip\", \"xo-chip\"]");
                }

                val = argv[i + 1];

                if (val == "chip8") {
                    platform = CHIP8;
                } else if (val == "super-chip") {
                    platform = SUPER_CHIP;
                } else if (val == "xo-chip") {
                    platform = XO_CHIP;
                } else {
                    throw std::invalid_argument("argument --platform or -p not valid\npossible values: [\"chip8\", \"super-chip\", \"xo-chip\"]");
                }
            }
        }

        #ifdef DEBUG
            auto fn = [platform]() -> const char* {
                switch (platform) {
                    case CHIP8: return "chip-8";
                    case SUPER_CHIP: return "super-chip";
                    case XO_CHIP: return "xo-chip";
                    default: return "unknown";
                }
            };
            std::cout << "[DEBUG] platform selected = " << fn() << std::endl;
        #endif

        return platform;
    }

    /// @brief imposta la piattaforma CHIP-8 o SUPER-CHIP
    /// @version 1.0    al momento serve solo per modificare
    ///                 il comportamento di FX65 e FX55
    /// @param arg  argomento passato al programma
    // int use_platform(const char& arg) {

        

    //     if (&arg == "--platform" || &arg == "-p") {

    //     }
    // }

};
