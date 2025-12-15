#ifndef SCREEN_H
#define SCREEN_H

#include "SDL.h"
#include "SDL_ttf.h"
#include "SDL_image.h"
#include <iostream>
#include <vector>
using namespace std;

class Screen {
public:
	Screen() {}
	virtual void update() = 0;
	virtual void render(SDL_Renderer* renderer) = 0;
	~Screen() {}
protected:
	vector<SDL_Texture*> textures;

	virtual void makeTextures(SDL_Renderer* renderer, TTF_Font* font) = 0;
	virtual void addRects() = 0;
};

#endif