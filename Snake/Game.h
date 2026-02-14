#pragma once
#include <SDL3/SDL.h>
#include "Snake.h"
#include "Food.h"
#include "Color.h"
using namespace std;

class Game
{
	private :

		int rows;
		int columns;
		int height;
		int width;
		Snake* snake;
		Food* food;
		SDL_Window* window; 
		SDL_Renderer* renderer;
		static Color patternColor1;
		static Color patternColor2;
	
	public :

		Game(int rows, int columns, int height, int width, SDL_Window* window, SDL_Renderer* renderer);

		bool lose();

		void render();

		void update();

		bool input();

		~Game();
};

