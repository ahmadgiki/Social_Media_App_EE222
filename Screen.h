#ifndef SCREEN_H
#define SCREEN_H

#include "SDL.h"
#include "SDL_ttf.h"
#include "SDL_image.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <random>
#include <iomanip>
#include <queue>
#include <unordered_map>
#include "Stack.h"
#include <windows.h>
#include <commdlg.h>
using namespace std;

class Screen {
public:
	Screen() : hand(nullptr), arrow(nullptr), ibeam(nullptr) {}
	virtual int handleEvent(SDL_Event e) = 0;
	virtual void update(SDL_Renderer* renderer, TTF_Font* font) = 0;
	virtual void render(SDL_Renderer* renderer) = 0;
	virtual ~Screen() {}
protected:
	vector<SDL_Texture*> textures;
	vector<SDL_Rect> rects;
	SDL_Cursor* hand;
	SDL_Cursor* arrow;
	SDL_Cursor* ibeam;
	static Stack s1;

	virtual void makeTextures(SDL_Renderer* renderer, TTF_Font* font) = 0;
	virtual void addRects() = 0;
	virtual bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) = 0;
};

#endif