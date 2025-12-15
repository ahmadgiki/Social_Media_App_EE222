#include "WelcomeScreen.h"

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

	//TTF_Font* font = TTF_OpenFont("font.ttf", 32);
	TTF_Font* font = TTF_OpenFont("Fonts/font.ttf", 48);

	bool running = 1;
	SDL_Event e;
	Screen* currentScreen = new WelcomeScreen(renderer, font);

	while (running) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT)
				running = false;
		}

		currentScreen->update();
		currentScreen->render(renderer);
		SDL_Delay(16);

	}

	delete currentScreen;
	TTF_CloseFont(font);
	TTF_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}