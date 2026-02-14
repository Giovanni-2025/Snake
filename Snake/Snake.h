#pragma once
#include <SDL3/SDL.h>
#include "Direction.h"
#include "Color.h"
class Snake
{
	private:

		int size;
		int lastTailPosx;
		int lastTailPosy;
		Direction direction;

		Color bodyColor1 = { 52, 74, 166, 255 };
		Color bodyColor2 = { 77, 109, 243, 255 };

		SDL_Window* window;
		SDL_Renderer* renderer;
		int height;
		int width;
		int rows;
		int columns;
		static SDL_Surface* headImage;

		class Node {
			public:
				int posx;
				int posy;
				Node* next;
				Node(int posx, int posy)
				{
					this->posx = posx;
					this->posy = posy;
					next = nullptr;
				}
		};

		Node* frontPtr;  
		Node* backPtr;

	public:

		Snake(int posx, int posy, SDL_Window* window, SDL_Renderer* renderer, int height, int width, int rows, int columns);

		void move();

		Direction getDirection();

		void setDirection(Direction direction);

		int getHeadPosx();

		int getHeadPosy();

		void eat();

		bool isSnake(int posx, int posy);

		bool Lose();

		void render();

		~Snake();
	
};

