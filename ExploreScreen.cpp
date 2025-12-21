#include "ExploreScreen.h"

ExploreScreen::ExploreScreen(SDL_Renderer* renderer, TTF_Font* font) {
	makeTextures(renderer, font);
	addRects();
	createSidebar(renderer, font);
	createTopbar(renderer, font);
	hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
	arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
	ibeam = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_IBEAM);

	getCurrentUser();
	loadPosts();
	current = postList.head;
	makeUserbar(renderer, font);
	postTexts.resize(5, nullptr);
	;
	selected = 1;
}
ExploreScreen::~ExploreScreen() {
	for (auto tex : textures) {
		SDL_DestroyTexture(tex);
	}
	for (auto text : sidebarTexts) {
		SDL_DestroyTexture(text);
	}
	for (auto text : topTexts) {
		SDL_DestroyTexture(text);
	}
	for (auto text : userbarTexts) {
		SDL_DestroyTexture(text);
	}
	for (auto text : postTexts) {
		SDL_DestroyTexture(text);
	}
	SDL_FreeCursor(hand);
	SDL_FreeCursor(arrow);
	SDL_FreeCursor(ibeam);
}

int ExploreScreen::handleEvent(SDL_Event e) {
	if (e.type == SDL_MOUSEBUTTONDOWN) {
		int mouseX = e.button.x;
		int mouseY = e.button.y;

		for (size_t i = 0; i < sidebarButtons.size(); i++) {
			if (isMouseOverRect(mouseX, mouseY, sidebarButtons[i])) {
				if (i == 1) {
					s1.push(3);
					return 4;
				}
			}
		}
		for (size_t i = 0; i < topButtons.size(); i++) {
			if (isMouseOverRect(mouseX, mouseY, topButtons[i])) {
				if (i == 0) {
					int r = s1.pop();
					return r;
				}
				else if (i == 1) {
					selected = 1;
					postList.clear();
					loadPosts();
					current = postList.head;
				}
				else if (i == 2) {
					postList.bubbleSortByLikes();
					current = postList.head;
					selected = 2;
				}
				else if (i == 3) {
					postList.insertionSortByTimeDesc();
					current = postList.head;
					selected = 3;
				}
				else if (i == 4) {
					postList.selectionSortByTimeAsc();
					current = postList.head;
					selected = 4;
				}
				else if (i == 5) {
					postList.mergeSortByLikesAsc();
					current = postList.head;
					selected = 5;
				}
				else {
					selected = i;
				}
			}
		}
		if (isMouseOverRect(mouseX, mouseY, { 400,450,50,50 })) {
			current->liked = !current->liked;
		}
	}
	if (e.type == SDL_KEYDOWN) {
		switch (e.key.keysym.sym) {
		case SDLK_UP:
			if (current && current->prev)
				current = current->prev;
			break;
		case SDLK_DOWN:
			if (current && current->next) {
				current = current->next;
			}
			break;
		}
	}
	return 3;
}

void ExploreScreen::update(SDL_Renderer* renderer, TTF_Font* font) {
	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	bool overAny = false;
	for (size_t i = 0; i < sidebarButtons.size(); i++) {
		if (isMouseOverRect(mouseX, mouseY, sidebarButtons[i])) {
			SDL_SetCursor(hand);
			overAny = true;
		}
	}
	for (size_t i = 0; i < topButtons.size(); i++) {
		if (isMouseOverRect(mouseX, mouseY, topButtons[i])) {
			SDL_SetCursor(hand);
			overAny = true;
		}
	}
	if (isMouseOverRect(mouseX, mouseY, { 400,450,50,50 })) {
		SDL_SetCursor(hand);
		overAny = true;
	}
	if (!overAny) {
		SDL_SetCursor(arrow);
	}
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = IMG_Load((current->src).c_str());
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	postTexts[0] = texture;
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, current->username.c_str(), { 0,0,0,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	postTexts[1] = texture;
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, current->caption.c_str(), { 0,0,0,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	postTexts[2] = texture;
	SDL_FreeSurface(surface);

	surface = IMG_Load("assets/heart.png");
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	postTexts[3] = texture;
	SDL_FreeSurface(surface);

	string likes = current->likes;
	if (current->liked) {
		int likeCount = stoi(current->likes);
		likeCount++;
		likes = to_string(likeCount);
	}

	surface = TTF_RenderText_Solid(font, likes.c_str(), { 0,0,0,255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	postTexts[4] = texture;
	SDL_FreeSurface(surface);
}

void ExploreScreen::render(SDL_Renderer* renderer) {
	SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
	SDL_RenderClear(renderer);

	for (auto r : rects) {
		SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
		SDL_RenderFillRect(renderer, &r);
	}

	for (size_t i = 0; i < sidebarButtons.size(); i++) {
		if (i == 0)
			SDL_SetRenderDrawColor(renderer, 44, 129, 222, 255);
		else
			SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
		SDL_RenderFillRect(renderer, &sidebarButtons[i]);
		SDL_Rect textRect = { sidebarButtons[i].x + 50, sidebarButtons[i].y + 10, 100, 30 };
		SDL_RenderCopy(renderer, sidebarTexts[i], nullptr, &textRect);
	}
	for (size_t i = 0; i < topButtons.size(); i++) {
		if (i == 0)
			SDL_SetRenderDrawColor(renderer, 207, 4, 4, 255);
		else if (i == selected)
			SDL_SetRenderDrawColor(renderer, 44, 129, 222, 255);
		else
			SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
		SDL_RenderFillRect(renderer, &topButtons[i]);
		SDL_Rect textRect = { topButtons[i].x + 10, topButtons[i].y + 5, topButtons[i].w - 20, 20 };
		SDL_RenderCopy(renderer, topTexts[i], nullptr, &textRect);
	}
	for (size_t i = 0; i < userbar.size(); i++) {
		SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
		SDL_RenderFillRect(renderer, &userbar[i]);
	}

	SDL_Rect textRect = { 200,50,700,400 };
	SDL_RenderCopy(renderer, postTexts[0], nullptr, &textRect);

	SDL_Rect textUser = { 210, 465, 0, 30 };
	for (int i = 0; i < current->username.length(); ++i) {
		textUser.w += 10;
	}
	SDL_RenderCopy(renderer, postTexts[1], nullptr, &textUser);

	SDL_Rect textCap = { 210,510,0,30 };
	for (int i = 0; i < current->caption.length(); ++i) {
		textCap.w += 10;
	}
	SDL_RenderCopy(renderer, postTexts[2], nullptr, &textCap);

	if (current->liked) {
		SDL_Rect likeBack = { 400,450,50,50 };
		SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
		SDL_RenderFillRect(renderer, &likeBack);
	}

	SDL_Rect likeIcon = { 400,450,50,50 };
	SDL_RenderCopy(renderer, postTexts[3], nullptr, &likeIcon);

	SDL_Rect likeText = { 460, 465, 0,30 };
	for (int i = 0; i < current->likes.length(); ++i) {
		likeText.w += 10;
	}
	SDL_RenderCopy(renderer, postTexts[4], nullptr, &likeText);

	SDL_RenderPresent(renderer);
}

void ExploreScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {

}

void ExploreScreen::addRects() {

}

bool ExploreScreen::isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) {
	return (mouseX >= rect.x && mouseX <= rect.x + rect.w &&
		mouseY >= rect.y && mouseY <= rect.y + rect.h);
}

void ExploreScreen::createSidebar(SDL_Renderer* renderer, TTF_Font* font) {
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

void ExploreScreen::createTopbar(SDL_Renderer* renderer, TTF_Font* font) {
	rects.push_back({ 200, 0, 700, 50 });

	topButtons.push_back({ 230, 10, 80, 30 });
	topButtons.push_back({ 340, 10, 100, 30 });
	topButtons.push_back({ 450, 10, 60, 30 });
	topButtons.push_back({ 520, 10, 80, 30 });
	topButtons.push_back({ 610, 10, 80, 30 });
	topButtons.push_back({ 700, 10, 80, 30 });

	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = TTF_RenderText_Solid(font, "Back", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Reccomended", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Top", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Newest", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Oldest", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);

	surface = TTF_RenderText_Solid(font, "Lowest", { 0, 0, 0, 225 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	topTexts.push_back(texture);
	SDL_FreeSurface(surface);
}

void ExploreScreen::makeUserbar(SDL_Renderer* renderer, TTF_Font* font) {
	rects.push_back({ 200, 450, 700, 150 });

	userbar.push_back({ 200, 460, 200, 40 });
	userbar.push_back({ 200, 500, 700, 100 });
}

vector<string> ExploreScreen::parsePostLine(const string& line) {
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

vector<string> ExploreScreen::parseCSVLine(const string& line) {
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

void ExploreScreen::getCurrentUser() {
	ifstream file("app_data/currentsession.txt");
	string line;
	getline(file, line);

	size_t commaPos = line.find(',');
	currentUserID = line.substr(0, commaPos);
	currentUsername = line.substr(commaPos + 1);

	while (!currentUserID.empty() && isspace(currentUserID.back()))
		currentUserID.pop_back();

	while (!currentUsername.empty() && isspace(currentUsername.back()))
		currentUsername.pop_back();
}

void ExploreScreen::loadPosts() {
	ifstream file("app_data/posts.txt");
	string line;
	while (getline(file, line)) {
		vector<string> fields = parsePostLine(line);
		if (fields.size() >= 6) {
			postList.append(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5]);
		}
	}
}