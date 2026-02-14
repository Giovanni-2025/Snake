#include <random>
#include "Game.h"

Color Game::patternColor1 = { 142, 204, 57, 255 };
Color Game::patternColor2 = { 167, 217, 72, 255 };

Game::Game(int rows, int columns, int height, int width, SDL_Window* window, SDL_Renderer* renderer)
{
	this->rows = rows;
	this->columns = columns;
	this->height = height;
	this->width = width;

	this->window = window;
	this->renderer = renderer;

    snake = new Snake((width / columns) * (columns / 2), (height / rows) * (rows / 2), window, renderer, height, width, rows, columns);
    food = new Food((width / columns) * (columns / 2) + (width / columns) * 5, (height / rows) * (rows / 2), rows, columns, height, width, window, renderer);
}

bool Game::lose()
{
    return snake->Lose();
}

void Game::render()
{
    // Draw grid
    for (int i = 0; i < width; i += width / columns)
    {
        for (int j = 0; j < height; j += height / rows)
        {
            if ((i / (width / columns) + j / (height / rows)) % 2 == 0)
                SDL_SetRenderDrawColor(renderer, patternColor1.r, patternColor1.g, patternColor1.b, patternColor1.a);
            else
                SDL_SetRenderDrawColor(renderer, patternColor2.r, patternColor2.g, patternColor2.b, patternColor2.a);

            SDL_FRect tile = { i, j, width / columns, height / rows };
            SDL_RenderFillRect(renderer, &tile);
        }
    }

    // Draw Food
    food->render();

    // Draw Snake
    snake->render();
    
    SDL_RenderPresent(renderer);

}

void Game::update()
{
    if (snake->getHeadPosx() == food->getPosx() && snake->getHeadPosy() == food->getPosy())
    {
        snake->eat();
        while (true)
        {
            srand(time(0));
            int posx = rand() % columns * (width / columns);

            srand(time(0));
            int posy = rand() % rows * (height / rows);

            if (!snake->isSnake(posx, posy))
            {
                food->setPosx(posx);
                food->setPosy(posy);
                break;
            }
        }
    }
    snake->move();

}

bool Game::input()
{
    SDL_Event input;

    while (SDL_PollEvent(&input))
    {
        if (input.type == SDL_EVENT_KEY_DOWN)
        {
            switch (input.key.key)
            {
            case SDLK_ESCAPE:
                return 0;
                break;

            case SDLK_UP:
                if (snake->getDirection() != Down) {
                    snake->setDirection(Up);
                }
                break;

            case SDLK_DOWN:
                if (snake->getDirection() != Up) {
                    snake->setDirection(Down);
                }
                break;

            case SDLK_LEFT:
                if (snake->getDirection() != Right) {
                    snake->setDirection(Left);
                }
                break;

            case SDLK_RIGHT:
                if (snake->getDirection() != Left) {
                    snake->setDirection(Right);
                }
                break;
            }
        }
    }
    return 1;
}

Game::~Game()
{
    snake->~Snake();
    
    delete food;
}
