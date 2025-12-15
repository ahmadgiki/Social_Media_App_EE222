#include "WelcomeScreen.h"

WelcomeScreen::WelcomeScreen(SDL_Renderer* renderer, TTF_Font* font) {
	addRects();
	makeTextures(renderer, font);
}
WelcomeScreen::~WelcomeScreen() {
	for (auto tex : textures) {
		SDL_DestroyTexture(tex);
	}
}

void WelcomeScreen::update() {

}

void WelcomeScreen::render(SDL_Renderer* renderer) {

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 74, 93, 249, 255);
	for (auto rect : rectsOrange) {
		SDL_RenderFillRect(renderer, &rect);
	}

	SDL_Rect dst1 = { 370,300,150,45 };
	SDL_RenderCopy(renderer, textures[0], NULL, &dst1);
	SDL_Rect dst2 = { 360,395,180,50 };
	SDL_RenderCopy(renderer, textures[1], NULL, &dst2);
	SDL_Rect dst3 = { 360,195,180,200 };
	SDL_RenderCopy(renderer, textures[2], NULL, &dst3);

	SDL_RenderPresent(renderer);

}

void WelcomeScreen::addRects() {
	rectsOrange.push_back({ 350, 300, 200, 50 });
	rectsOrange.push_back({ 350, 400, 200, 50 });
}

void WelcomeScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = TTF_RenderText_Blended(font, "Log-in", { 255,255,255,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Register", { 255,255,255,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = IMG_Load("Assets/logo.png");
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

}