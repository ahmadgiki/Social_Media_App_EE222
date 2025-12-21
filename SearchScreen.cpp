#include "SearchScreen.h"

SearchScreen::SearchScreen(SDL_Renderer* renderer, TTF_Font* font) {
	makeTextures(renderer, font);
	addRects();
	createSidebar(renderer, font);
	hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
	arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
	ibeam = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_IBEAM);

	active = found =  false;
	made = true;
	counter = 70;
	posts = 0;
}
SearchScreen::~SearchScreen() {
	for (auto tex : textures) {
		SDL_DestroyTexture(tex);
	}
	for (auto text : sidebarTexts) {
		SDL_DestroyTexture(text);
	}
	for (auto text : FT) {
		SDL_DestroyTexture(text);
	}
	SDL_FreeCursor(hand);
	SDL_FreeCursor(arrow);
	SDL_FreeCursor(ibeam);
}

int SearchScreen::handleEvent(SDL_Event e) {
	if (e.type == SDL_TEXTINPUT && active && e.text.text[0] != ' ') {
		username += e.text.text;
		if(dstUsername.w < 190)
			dstUsername.w += 10;
	}
	if (e.type == SDL_KEYDOWN) {
		if (e.key.keysym.sym == 8) {
			if (active && username != "") {
				if (username.length() < 18 && dstUsername.w > 0)
					dstUsername.w -= 10;
				username.pop_back();
			}
		}
	}
	if (e.type == SDL_MOUSEBUTTONDOWN) {
		int mouseX = e.button.x;
		int mouseY = e.button.y;

		for (size_t i = 0; i < sidebarButtons.size(); i++) {
			if (isMouseOverRect(mouseX, mouseY, sidebarButtons[i])) {
				if (i == 0) {
					s1.push(4);
					return 3;
				}
			}
		}
		bool changed = false;
		for (size_t i = 0; i < rects.size(); ++i) {
			if (isMouseOverRect(mouseX, mouseY, rects[i])) {
				active = true;
				changed = true;
			}
		}
		if (!changed) {
			active = false;
		}

		if (isMouseOverRect(mouseX, mouseY, rects[2]) && username != "") {
			getInfo();
		}
	}
	return 4;
}

void SearchScreen::update(SDL_Renderer* renderer, TTF_Font* font) {
	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	if (found) {
		if(!made)
			makeFT(renderer, font);
	}

	if (counter > 0) {
		counter--;
	}
	else {
		counter = 70;
	}

	bool overAny = false;
	for (size_t i = 0; i < sidebarButtons.size(); i++) {
		if (isMouseOverRect(mouseX, mouseY, sidebarButtons[i])) {
			SDL_SetCursor(hand);
			overAny = true;
		}
	}
	for (size_t i = 0; i < rects.size(); ++i) {
		if (isMouseOverRect(mouseX, mouseY, rects[i]) && i != 2) {
			SDL_SetCursor(ibeam);
			overAny = true;
		}
	}
	if (isMouseOverRect(mouseX, mouseY, rects[2]) && username != "") {
		SDL_SetCursor(hand);
		overAny = true;
	}
	if (!overAny) {
		SDL_SetCursor(arrow);
	}

	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = TTF_RenderText_Solid(font, username.c_str(), {0, 0, 0, 225});
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	textures[1] = texture;
	SDL_FreeSurface(surface);
}

void SearchScreen::render(SDL_Renderer* renderer) {
	SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(renderer, &rects[0]);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, &rects[1]);

	if (found) {
		SDL_Rect rr = { dstUsername.x, dstUsername.y+200, dstUsername.w, dstUsername.h };
		SDL_RenderCopy(renderer, textures[1], NULL, &rr);

		SDL_Rect rs = { dstUsername.x, dstUsername.y + 250, dstUsername.w, dstUsername.h };
		SDL_RenderCopy(renderer, FT[0], NULL, &rs);

		SDL_Rect ss = { dstUsername.x, dstUsername.y + 300, dstUsername.w, dstUsername.h };
		SDL_RenderCopy(renderer, FT[1], NULL, &ss);
	}

	if(username == "")
		SDL_SetRenderDrawColor(renderer, 74, 74, 74, 255);
	else
		SDL_SetRenderDrawColor(renderer, 24, 135, 219, 255);
	SDL_RenderFillRect(renderer, &rects[2]);

	for (size_t i = 0; i < sidebarButtons.size(); i++) {
		if (i == 1)
			SDL_SetRenderDrawColor(renderer, 44, 129, 222, 255);
		else
			SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
		SDL_RenderFillRect(renderer, &sidebarButtons[i]);
		SDL_Rect textRect = { sidebarButtons[i].x + 50, sidebarButtons[i].y + 10, 100, 30 };
		SDL_RenderCopy(renderer, sidebarTexts[i], nullptr, &textRect);
	}

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_Rect dstBl = {dstUsername.x + dstUsername.w,dstUsername.y,2,dstUsername.h};
	if (active && counter <= 35) {
		SDL_RenderFillRect(renderer, &dstBl);
	}

	SDL_Rect dst = {450, 40, 200, 50};
	SDL_RenderCopy(renderer, textures[0], NULL, &dst);

	SDL_RenderCopy(renderer, textures[1], NULL, &dstUsername);

	SDL_RenderPresent(renderer);
}

void SearchScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = TTF_RenderText_Solid(font, "Enter a username:", { 0,0,0,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	textures.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, username.c_str(), {0,0,0,255});
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	textures.push_back(texture);
	SDL_FreeSurface(surface);
}

void SearchScreen::addRects() {
	//Background
	rects.push_back({450,100,200,50});

	//ForeGround
	rects.push_back({ 452, 102, 196, 46 });

	//Button
	rects.push_back({670, 100, 50, 50});
}

bool SearchScreen::isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) {
	return (mouseX >= rect.x && mouseX <= rect.x + rect.w &&
		mouseY >= rect.y && mouseY <= rect.y + rect.h);
}

void SearchScreen::createSidebar(SDL_Renderer* renderer, TTF_Font* font) {
	rects.push_back({ 0, 0, 200, 600 });

	sidebarButtons.push_back({ 0, 100, 200, 50 });
	sidebarButtons.push_back({ 0, 160, 200, 50 });

	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = TTF_RenderText_Solid(font, "Explore", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	sidebarTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Search", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	sidebarTexts.push_back(texture);
	SDL_FreeSurface(surface);
}

vector<string> SearchScreen::parsePostLine(const string& line) {
	vector<string> res;
	string field;
	bool inQuotes = false;

	for (char c : line) {
		if (c == '"') inQuotes = !inQuotes;
		else if (c == ',' && !inQuotes) {
			res.push_back(field);
			field.clear();
		}
		else {
			field += c;
		}
	}
	res.push_back(field);
	return res;
}

vector<string> SearchScreen::parseCSVLine(const string& line) {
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

void SearchScreen::getInfo() {

	ifstream file("app_data/users.txt");
	string line;

	found = false;
	posts = 0;
	while (getline(file, line)) {
		vector<string> fields = parseCSVLine(line);
		if (fields[1] == username) {
			made = false;
			found = true;
			id = fields[0];
			ifstream file2("app_data/posts.txt");
			string line2;
			while (getline(file2, line2)) {
				vector<string> parts = parsePostLine(line2);
				if (parts[1] == username) {
					posts++;
				}
			}
			file2.close();
			break;
		}
	}
	file.close();

}

void SearchScreen::makeFT(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	for (auto t : FT) SDL_DestroyTexture(t);
	FT.clear();

	made = true;

	stringstream ss;
	ss << posts;
	std::string str = ss.str();
	str = "Posts: " + str;
	const char* c_strs = str.c_str();

	surface = TTF_RenderText_Solid(font, c_strs, { 0,0,0,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	FT.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, id.c_str(), {0,0,0,255});
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	FT.push_back(texture);
	SDL_FreeSurface(surface);
}