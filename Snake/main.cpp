#include <SDL3/SDL.h>
#include <iostream>
#include "Game.h"

int main(int argc, char* argv[])
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int current = 0;
    bool running = true;

    int height = 1080;
    int width = 1920;
    int delay = 100;
    int cellSize = 60;
    int rows = height / cellSize;
    int columns = width / cellSize;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return -1;
    }

    window = SDL_CreateWindow("SDL3 Window", width, height, SDL_WINDOW_BORDERLESS);
    renderer = SDL_CreateRenderer(window, nullptr);

    Game game(rows, columns, height, width, window, renderer);

    while (game.input())
    {
        if (SDL_GetTicks() - current > delay)
        {
            if (!game.lose())
            {
                game.update();
                game.render();
            }
            else
            {
                break;
            }
            current = SDL_GetTicks();
        }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 125);
    SDL_FRect rect = { 0,0,width,height };
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
        
    return 0;
}
