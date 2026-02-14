#include <queue>
#include "Snake.h"
#include "Direction.h"
using namespace std;

SDL_Surface* Snake::headImage = SDL_LoadBMP("assets/Head.bmp");

Snake::Snake(int posx, int posy, SDL_Window* window, SDL_Renderer* renderer, int height, int width, int rows , int columns)
{
	size = 3;
	direction = Right;

	frontPtr = new Node (posx , posy);
	Node* ptr = frontPtr;
	for (int i = 1; i < size; i++)
	{
		ptr->next = new Node(posx - (width / columns) * i, posy);
		ptr = ptr->next;
	}
	backPtr = ptr;

	this->lastTailPosx = backPtr->posx;
	this->lastTailPosy = backPtr->posy;
	this->window = window;
	this->renderer = renderer;
	this->height = height;
	this->width = width;
	this->rows = rows;
	this->columns = columns;
}

void Snake::move()
{
	lastTailPosx = backPtr->posx;
	lastTailPosy = backPtr->posy;

	Node* ptr = frontPtr->next;
	queue <int> posx;
	queue <int> posy;

	posx.push(frontPtr->posx);
	posy.push(frontPtr->posy);

	for (int i = 1; i < size; i++)
	{
		posx.push(ptr->posx);
		posy.push(ptr->posy);

		ptr->posx = posx.front();
		ptr->posy = posy.front();

		posx.pop();
		posy.pop();

		ptr = ptr->next;
	}

	switch (direction)
	{
	case Up:
		frontPtr->posy -= height / rows;
		break;
	case Down:
		frontPtr->posy += height / rows;
		break;
	case Right:
		frontPtr->posx += width / columns;
		break;
	case Left:
		frontPtr->posx -= width / columns;
		break;
	}

	if (frontPtr->posx < 0) frontPtr->posx = width - width / columns;
	if (frontPtr->posy < 0) frontPtr->posy = height - height / rows;
	if (frontPtr->posx > width - width / columns) frontPtr->posx = 0;
	if (frontPtr->posy > height - height / rows) frontPtr->posy = 0;
}

Direction Snake::getDirection()
{
	return direction;
}

void Snake::setDirection(Direction direction)
{
		this->direction = direction;
}

int Snake::getHeadPosx()
{
	return frontPtr->posx;
}

int Snake::getHeadPosy()
{
	return frontPtr->posy;
}

void Snake::eat() {
	Node* newNode = new Node(lastTailPosx, lastTailPosy);
	backPtr->next = newNode;
	backPtr = newNode;
	size++;
}

bool Snake::isSnake(int posx, int posy)
{
	Node* ptr = frontPtr;

	while (ptr != 0)
	{
		if (ptr->posx == posx && ptr->posy == posy)
		{
			return 1;
		}

		ptr = ptr->next;
	}

	return 0;
}

bool Snake::Lose()
{
	Node* ptr = frontPtr->next;
	while(ptr!=0)
	{
		if (frontPtr->posx == ptr->posx && frontPtr->posy == ptr->posy)
		{
			return 1;
		}
		ptr = ptr->next;
	}
	return 0;
}

void Snake::render()
{
	bool body = true;
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, headImage);
	SDL_FRect rect = { frontPtr->posx, frontPtr->posy , width / columns , height / rows };

	switch (direction)
	{
	case Up:
		SDL_RenderTextureRotated(renderer, texture, NULL, &rect, 0, NULL, SDL_FLIP_NONE);
		break;
	case Down:
		SDL_RenderTextureRotated(renderer, texture, NULL, &rect, 180, NULL, SDL_FLIP_NONE);
		break;
	case Right:
		SDL_RenderTextureRotated(renderer, texture, NULL, &rect, 90, NULL, SDL_FLIP_NONE);
		break;
	case Left:
		SDL_RenderTextureRotated(renderer, texture, NULL, &rect, 270, NULL, SDL_FLIP_NONE);
		break;
	}

	Node* ptr = frontPtr->next;

	while (ptr != 0)
	{
		rect.x = ptr->posx;
		rect.y = ptr->posy;
		rect.w = width / columns;
		rect.h = height / rows;

		if (body)
		{
			SDL_SetRenderDrawColor(renderer, bodyColor1.r, bodyColor1.g, bodyColor1.b, bodyColor1.a);
			SDL_RenderFillRect(renderer, &rect);
			body = false;
		}
		else
		{
			SDL_SetRenderDrawColor(renderer, bodyColor2.r, bodyColor2.g, bodyColor2.b, bodyColor2.a);
			SDL_RenderFillRect(renderer, &rect);
			body = true;
		}

		ptr = ptr->next;
	}
	SDL_DestroyTexture(texture);
}

Snake::~Snake()
{
	Node* ptr = frontPtr;

	while (ptr != 0)
	{
		Node* temp = ptr;
		ptr = ptr->next;
		delete temp;
	}

}
