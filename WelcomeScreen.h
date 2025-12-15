#ifndef WELCOMESCREEN_H
#define WELCOMESCREEN_H

#include "Screen.h"

class WelcomeScreen : public Screen {
public:
	WelcomeScreen(SDL_Renderer* renderer, TTF_Font* font);
	void update() override;
	void render(SDL_Renderer* renderer) override;
	void addRects() override;
	void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
	~WelcomeScreen();
private:
	vector<SDL_Rect> rectsOrange;
};

#endif