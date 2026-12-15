# Versione minima di CMake richiesta
cmake_minimum_required(VERSION 3.16)

# Nome del progetto e linguaggio
project(chip8 LANGUAGES CXX)

# Usa C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.14
    GIT_SHALLOW    TRUE
)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)   # linka statico: niente DLL da copiare
set(SDL_STATIC ON  CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL3)

file(GLOB CHIP8_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)
add_executable(chip8 ${CHIP8_SOURCES})        

target_include_directories(chip8 PRIVATE inc)
target_include_directories(chip8 PRIVATE assets/font)
target_link_libraries(chip8 PRIVATE SDL3::SDL3)

# target_compile_definitions(chip8 PRIVATE DEBUG)