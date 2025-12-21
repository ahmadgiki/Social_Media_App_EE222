#ifndef REGISTERSCREEN_H
#define REGISTERSCREEN_H

#include "Screen.h"

class RegisterScreen : public Screen {
public:
	RegisterScreen(SDL_Renderer* renderer, TTF_Font* font);
	int handleEvent(SDL_Event e);
	void update(SDL_Renderer* renderer, TTF_Font* font) override;
	void render(SDL_Renderer* renderer) override;
	void addRects() override;
	void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
	bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) override;
	~RegisterScreen() override;
private:
	vector<SDL_Texture*> texts;
	string cursorState;
	bool active, mouseClicked, regActive;
	int button, counter;
	string username, password, passwordRep, secQ, secA;
	SDL_Rect dstT1 = { 328,120,0,35 };
	SDL_Rect dstT2 = { 328,200,0,35 };
	SDL_Rect dstT3 = { 328,280,0,35 };
	SDL_Rect dstT4 = { 328,360,0,35 };
	SDL_Rect dstT5 = { 328,440,0,35 };

	void verifyInfo();
	vector<string> parseCSVLine(const string& line);
	bool verU, verP;
};

#endif