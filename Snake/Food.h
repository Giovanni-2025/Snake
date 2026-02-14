#pragma once
#include <SDL3/SDL.h>
class Food
{
	private:

		int posx;
		int posy;
		int rows;
		int columns;
		int height;
		int width;
		SDL_Window* window;
		SDL_Renderer* renderer;
		static SDL_Surface* foodImage;

	public :

		Food(int posx, int posy, int rows, int columns, int height, int width, SDL_Window* window, SDL_Renderer* renderer);

		int getPosx();

		int getPosy();

		void setPosx(int posx);
		
		void setPosy(int posy);

		void render();
};

