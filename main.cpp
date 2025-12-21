#include "LoginScreen.h"
#include "RegisterScreen.h"
#include "RecoverScreen.h"
#include "ExploreScreen.h"
#include "SearchScreen.h"

void changeState(int& oldS, int& newS, Screen*& ptr, SDL_Renderer* renderer, TTF_Font* font);

int main(int argc, char* argv[])
{

	SDL_Init(SDL_INIT_EVERYTHING);
	TTF_Init();
	IMG_Init(SDL_INIT_EVERYTHING);

	SDL_Window* window = SDL_CreateWindow(
		"Social Media App",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		900, 600,
		SDL_WINDOW_SHOWN
	);

	SDL_Renderer* renderer = SDL_CreateRenderer(
		window,
		-1,
		SDL_RENDERER_ACCELERATED
	);

	TTF_Font* font = TTF_OpenFont("Fonts/font.ttf", 36);

	SDL_StartTextInput();
	bool running = 1;
	int state = 0, newState = 0;
	SDL_Event e;
	Screen* currentScreen = new LoginScreen(renderer, font);

	while (running) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT)
				running = false;

			newState = currentScreen->handleEvent(e);
			if (state != newState) {
				changeState(state, newState, currentScreen, renderer, font);
				continue;
			}
		}
		currentScreen->update(renderer, font);
		currentScreen->render(renderer);
		SDL_Delay(16);

	}

	remove("app_data/currentsession.txt");
	delete currentScreen;
	SDL_StopTextInput();
	TTF_CloseFont(font);
	TTF_Quit();
	IMG_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}

void changeState(int& oldS, int& newS, Screen*& ptr,
	SDL_Renderer* renderer, TTF_Font* font)
{
	oldS = newS;
	delete ptr;

	if (newS == 0)
		ptr = new LoginScreen(renderer, font);
	else if (newS == 1)
		ptr = new RegisterScreen(renderer, font);
	else if (newS == 2)
		ptr = new RecoverScreen(renderer, font);
	else if (newS == 3)
		ptr = new ExploreScreen(renderer, font);
	else if (newS == 4)
		ptr = new SearchScreen(renderer, font);
}