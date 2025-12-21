#include "LoginScreen.h"

LoginScreen::LoginScreen(SDL_Renderer* renderer, TTF_Font* font) {
	addRects();
	makeTextures(renderer, font);
	ibeam = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_IBEAM);
	hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
	arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
	loadUsers(users);
	cursorState = "arrow";
	active = logActive = verU = verP = 0;
	button = 1;
	username = "";
	password = "";
	mouseClicked = 0;
	counter = 0;
	while (!s1.isEmpty())
		s1.pop();
}
LoginScreen::~LoginScreen() {
	for (auto tex : textures) {
		SDL_DestroyTexture(tex);
	}
	for (auto tex : texts) {
		SDL_DestroyTexture(tex);
	}

	SDL_FreeCursor(hand);
	SDL_FreeCursor(arrow);
	SDL_FreeCursor(ibeam);
}

int LoginScreen::handleEvent(SDL_Event e) {

	if (e.type == SDL_TEXTINPUT && e.text.text[0] != ' ') {
		if (active && button == 1) {
			username += e.text.text;
			if (dstT1.w < 220)
				dstT1.w += 10;
		}
		else if (active && button == 2) {
			password += e.text.text;
			if (dstT2.w < 220)
				dstT2.w += 10;
		}
	}
	if (e.type == SDL_KEYDOWN) {
		if (e.key.keysym.sym == 8) {
			if (active && button == 1 && dstT1.w > 0) {
				if (username.length() <= 22)
					dstT1.w -= 10;
				username.pop_back();
			}
			if (active && button == 2 && dstT2.w > 0) {
				if (password.length() <= 22)
					dstT2.w -= 10;
				password.pop_back();
			}
		}
	}
	if (e.type == SDL_MOUSEBUTTONDOWN) {
		int mx = e.button.x;
		int my = e.button.y;

		if (isMouseOverRect(mx, my, rects[2])) {
			active = 1;
			button = 1;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[3])) {
			active = 1;
			button = 2;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[4])) {
			return 1;
		}
		else if (isMouseOverRect(mx, my, rects[5])) {
			return 2;
		}
		else if (isMouseOverRect(mx, my, rects[6]) && logActive) {
			if (users.checkLogin(username, password)) {
				return 3;
			}
			else {
				verU = verP = 1;
			}
		}
		else {
			active = 0;
		}
	}
	return 0;
}

void LoginScreen::update(SDL_Renderer* renderer, TTF_Font* font) {
	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	if (active && counter > 0) {
		counter--;
	}
	else if (active && counter == 0) {
		counter = 70;
	}

	if (username != "" && password != "") {
		logActive = true;
	}
	else {
		logActive = false;
	}

	if (isMouseOverRect(mouseX, mouseY, rects[2]) || isMouseOverRect(mouseX, mouseY, rects[3])) {
		if (cursorState != "ibeam") {
			cursorState = "ibeam";
			SDL_SetCursor(ibeam);
		}
	}
	else if (isMouseOverRect(mouseX, mouseY, rects[4]) || isMouseOverRect(mouseX, mouseY, rects[5]) || (isMouseOverRect(mouseX, mouseY, rects[6]) && logActive)) {
		if (cursorState != "hand") {
			cursorState = "hand";
			SDL_SetCursor(hand);
		}
	}
	else if (cursorState != "arrow") {
		cursorState = "arrow";
		SDL_SetCursor(arrow);
	}

	if (active) {
		if (button == 1) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, username.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[0] = texture;
		}
		else {
			SDL_Surface* surface = TTF_RenderText_Blended(font, password.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[1] = texture;
		}
	}
}


void LoginScreen::render(SDL_Renderer* renderer) {

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(renderer, &rects[0]);
	SDL_RenderFillRect(renderer, &rects[1]);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, &rects[2]);
	SDL_RenderFillRect(renderer, &rects[3]);

	SDL_SetRenderDrawColor(renderer, 255, 69, 128, 255);
	if (verU) {
		SDL_RenderFillRect(renderer, &rects[7]);
		SDL_Rect dst = { 590,270,180,20 };
		SDL_RenderCopy(renderer, textures[8], NULL, &dst);
	}
	if (verP) {
		SDL_RenderFillRect(renderer, &rects[8]);
		SDL_Rect dst = { 590,360,180,20 };
		SDL_RenderCopy(renderer, textures[9], NULL, &dst);
	}

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	if (active && button == 1 && counter <= 35) {
		SDL_Rect bl1 = { dstT1.x + dstT1.w + 2, dstT1.y + 4, 2, dstT1.h - 8 };
		SDL_RenderFillRect(renderer, &bl1);
	}
	if (active && button == 2 && counter <= 35) {
		SDL_Rect bl2 = { dstT2.x + dstT2.w + 2, dstT2.y + 4, 2, dstT2.h - 8 };
		SDL_RenderFillRect(renderer, &bl2);
	}

	if (!logActive)
		SDL_SetRenderDrawColor(renderer, 66, 71, 74, 255);
	else
		SDL_SetRenderDrawColor(renderer, 70, 84, 254, 255);
	SDL_RenderFillRect(renderer, &rects[6]);

	SDL_Rect dst1 = { 320,225,60,30 };
	SDL_RenderCopy(renderer, textures[1], NULL, &dst1);
	SDL_Rect dst2 = { 320,315,60,30 };
	SDL_RenderCopy(renderer, textures[2], NULL, &dst2);
	SDL_Rect dst3 = { 290,80,300,100 };
	SDL_RenderCopy(renderer, textures[0], NULL, &dst3);
	SDL_Rect dst4 = { 320,500,180,30 };
	SDL_RenderCopy(renderer, textures[3], NULL, &dst4);
	SDL_Rect dst5 = { 510,505,55,25 };
	SDL_RenderCopy(renderer, textures[4], NULL, &dst5);
	SDL_Rect dst6 = { 320,525,180,30 };
	SDL_RenderCopy(renderer, textures[5], NULL, &dst6);
	SDL_Rect dst7 = { 510,530,55,25 };
	SDL_RenderCopy(renderer, textures[6], NULL, &dst7);
	SDL_Rect dst8 = { 390,430,80,25 };
	SDL_RenderCopy(renderer, textures[7], NULL, &dst8);

	SDL_RenderCopy(renderer, texts[0], NULL, &dstT1);
	SDL_RenderCopy(renderer, texts[1], NULL, &dstT2);

	SDL_RenderPresent(renderer);

}

void LoginScreen::addRects() {
	// Input Background Rects
	rects.push_back(SDL_Rect{ 320,255,240,50 });
	rects.push_back(SDL_Rect{ 320,345,240,50 });
	//Input Foreground Rects
	rects.push_back(SDL_Rect{ 325,260,230,40 });
	rects.push_back(SDL_Rect{ 325,350,230,40 });

	//Screen Change Rects
	rects.push_back(SDL_Rect{ 510,510,55,20 });
	rects.push_back(SDL_Rect{ 510,535,55,20 });

	// Login Button
	rects.push_back(SDL_Rect{ 320,420,240,50 });

	//Error Rects
	rects.push_back(SDL_Rect{ 580,260,200,40 });
	rects.push_back(SDL_Rect{ 580,350,200,40 });
}

void LoginScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = IMG_Load("Assets/Login.png");
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Username", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Password", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Don't have an account?", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Register", { 5, 95, 150, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Forgot your password?", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Recover", { 5, 95, 150, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Login", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Username not found", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Incorrect password!", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, username.c_str(), { 50, 50, 50, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, password.c_str(), { 20, 20, 20, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

}

bool LoginScreen::isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) {
	return (mouseX >= rect.x &&
		mouseX <= rect.x + rect.w &&
		mouseY >= rect.y &&
		mouseY <= rect.y + rect.h);
}

void LoginScreen::loadUsers(HashTable& ht) {
	ifstream file("app_data/users.txt");
	string line;

	while (getline(file, line)) {
		vector<string> fields = parseCSVLine(line);
		string username = fields[1];
		string encPass = fields[2];
		string ID = fields[0];
		ht.insert(username, encPass, ID);
	}
	file.close();
}

vector<string> LoginScreen::parseCSVLine(const string& line) {
	vector<string> result;
	string field;
	bool inQuotes = false;

	for (size_t i = 0; i < line.length(); ++i) {
		char c = line[i];
		if (c == '"') {
			inQuotes = !inQuotes;
		}
		else if (c == ',' && !inQuotes) {
			result.push_back(field);
			field.clear();
		}
		else {
			field += c;
		}
	}
	result.push_back(field);
	return result;
}