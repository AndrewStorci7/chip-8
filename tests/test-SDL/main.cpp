#include <SDL3/SDL.h>
#include <iostream>

#define WIDTH 64
#define HEIGHT 32
#define SCALE 10

using namespace std;

int main(int argc, char* argv[]) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed", SDL_GetError());
        exit(1);
    }

    SDL_Window* window = SDL_CreateWindow("prova", WIDTH * SCALE, HEIGHT * SCALE, 0);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed", SDL_GetError());
        exit(1);
    }   

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    bool running = true;
    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 60, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_FRect pixel = {
            (float) 63 * SCALE,
            (float) 31 * SCALE,
            (float) SCALE,
            (float) SCALE
        };
        SDL_RenderFillRect(renderer, &pixel);
        // SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}