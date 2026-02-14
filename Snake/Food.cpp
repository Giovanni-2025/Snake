#include "Food.h"

SDL_Surface* Food::foodImage = SDL_LoadBMP("assets/Food.bmp");

Food::Food(int posx, int posy, int rows, int columns, int height, int width, SDL_Window* window, SDL_Renderer* renderer)
{
	this->posx = posx;
	this->posy = posy;
	this->rows = rows;
	this->columns = columns;
	this->height = height;
	this->width = width;
	this->window = window;
	this->renderer = renderer;
}

int Food::getPosx()
{
	return posx;
}

int Food::getPosy()
{
	return posy;
}

void Food::setPosx(int posx)
{
	this->posx = posx;
}

void Food::setPosy(int posy)
{
	this->posy = posy;
}

void Food::render()
{
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, foodImage);
	SDL_FRect rect = { posx, posy , width / columns , height / rows };
	SDL_RenderTextureRotated(renderer, texture, NULL, &rect, 0, NULL, SDL_FLIP_NONE);
	SDL_DestroyTexture(texture);
}
