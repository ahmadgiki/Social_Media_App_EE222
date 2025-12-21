#include "RecoverScreen.h"

RecoverScreen::RecoverScreen(SDL_Renderer* renderer, TTF_Font* font) {
	addRects();
	makeTextures(renderer, font);
	ibeam = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_IBEAM);
	hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
	arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
	cursorState = "arrow";
	active = searchActive = answerActive = passActive = 0;
	error1 = error2 = error3 = false;
	button = 1;
	counter = 70;
	phase = 1;
}
RecoverScreen::~RecoverScreen() {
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

int RecoverScreen::handleEvent(SDL_Event e) {

	if (e.type == SDL_TEXTINPUT && e.text.text[0] != ' ') {
		if (active && button == 1 && phase == 1) {
			username += e.text.text;
			if (dstT1.w < 220)
				dstT1.w += 10;
		}
		else if (active && button == 2 && phase == 2) {
			secA += e.text.text;
			if (dstT2.w < 220)
				dstT2.w += 10;
		}
		else if (active && button == 3 && phase == 3) {
			newPass += e.text.text;
			if (dstT3.w < 220)
				dstT3.w += 10;
		}
		else if (active && button == 4 && phase == 3) {
			repPass += e.text.text;
			if (dstT4.w < 220)
				dstT4.w += 10;
		}
	}
	if (e.type == SDL_KEYDOWN) {
		if (e.key.keysym.sym == 8) {
			if (active && button == 1 && phase == 1 && dstT1.w > 0) {
				if (username.length() <= 22)
					dstT1.w -= 10;
				username.pop_back();
			}
			if (active && button == 2 && phase == 2 && dstT2.w > 0) {
				if (secA.length() <= 22)
					dstT2.w -= 10;
				secA.pop_back();
			}
			if (active && button == 3 && phase == 3 && dstT3.w > 0) {
				if (newPass.length() <= 22)
					dstT3.w -= 10;
				newPass.pop_back();
			}
			if (active && button == 4 && phase == 3 && dstT4.w > 0) {
				if (repPass.length() <= 22)
					dstT4.w -= 10;
				repPass.pop_back();
			}
		}
	}
	if (e.type == SDL_MOUSEBUTTONDOWN) {
		int mx = e.button.x;
		int my = e.button.y;

		if (isMouseOverRect(mx, my, rects[11])) {
			return 0;
		}

		if (isMouseOverRect(mx, my, rects[4]) && phase == 1) {
			active = 1;
			button = 1;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[5]) && phase == 2) {
			active = 1;
			button = 2;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[6]) && phase == 3) {
			active = 1;
			button = 3;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[7]) && phase == 3) {
			active = 1;
			button = 4;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[8]) && searchActive) {
			if (verifyUsername()) {
				error1 = false;
				button = 2;
				active = true;
				phase = 2;
			}
			else {
				error1 = true;
			}
		}
		else if (isMouseOverRect(mx, my, rects[9]) && answerActive) {
			if (verifyAnswer()) {
				error2 = false;
				phase = 3;
			}
			else {
				error2 = true;
			}
		}
		else if (isMouseOverRect(mx, my, rects[10]) && passActive) {
			if (newPass == repPass) {
				ofstream file("app_data/usersNEW.txt");
				ifstream file2("app_data/users.txt");
				string line;

				while (getline(file2, line)) {
					vector<string> field = parseCSVLine(line);
					if (field[1] == username) {
						userID = field[0];
						continue;
					}
					else {
						file << field[0] << "," << field[1] << "," << field[2] << ",\"" << field[3] << "\",\"" << field[4] << "\"\n";
					}
				}
				file2.close();
				string p;
				for (int i = newPass.length() - 1; i >= 0; --i) {
					p += newPass[i];
				}
				for (int i = 0; i < p.length(); ++i) {
					p[i] = p[i] + 1;
				}
				string aa;
				for (int i = secA.length() - 1; i >= 0; --i) {
					aa += secA[i];
				}
				for (int i = 0; i < aa.length(); ++i) {
					aa[i] = aa[i] + 1;
				}
				file << userID << "," << username << "," << p << ",\"" << question << "\",\"" << aa << "\"\n";
				file.close();
				remove("app_data/users.txt");
				rename("app_data/usersNEW.txt", "app_data/users.txt");
				return 0;
			}
			else {
				error3 = true;
			}
		}
		else {
			active = 0;
		}
	}
	return 2;
}

void RecoverScreen::update(SDL_Renderer* renderer, TTF_Font* font) {
	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	if (active && counter > 0) {
		counter--;
	}
	else if (active && counter == 0) {
		counter = 70;
	}

	if (phase == 1 && username != "") {
		searchActive = true;
	}
	else if (phase == 2 && secA != "") {
		answerActive = true;
	}
	else if (phase == 3 && newPass != "" && repPass != "") {
		passActive = true;
	}
	else {
		searchActive = false;
		answerActive = false;
		passActive = false;
	}

	if ((isMouseOverRect(mouseX, mouseY, rects[4]) && phase == 1) || (isMouseOverRect(mouseX, mouseY, rects[5]) && phase == 2)
		|| (isMouseOverRect(mouseX, mouseY, rects[6]) && phase == 3) || (isMouseOverRect(mouseX, mouseY, rects[7]) && phase == 3)) {
		if (cursorState != "ibeam") {
			cursorState = "ibeam";
			SDL_SetCursor(ibeam);
		}
	}
	else if ((isMouseOverRect(mouseX, mouseY, rects[8]) && searchActive) || (isMouseOverRect(mouseX, mouseY, rects[9]) && answerActive) ||
		(isMouseOverRect(mouseX, mouseY, rects[10]) && passActive) || isMouseOverRect(mouseX, mouseY, rects[11])) {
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
		if (button == 2) {
			SDL_Surface* su = TTF_RenderText_Blended(font, question.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* te = SDL_CreateTextureFromSurface(renderer, su);
			SDL_FreeSurface(su);
			if (textures[3]) SDL_DestroyTexture(textures[3]);
			textures[3] = te;

			SDL_Surface* surface = TTF_RenderText_Blended(font, secA.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[1] = texture;
		}
		if (button == 3) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, newPass.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[2] = texture;
		}
		if (button == 4) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, repPass.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[3] = texture;
		}
	}
}

void RecoverScreen::render(SDL_Renderer* renderer) {
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 215, 0, 0, 100);
	SDL_RenderFillRect(renderer, &rects[11]);
	SDL_Rect backDst = { 23,20,70,30 };
	SDL_RenderCopy(renderer, textures[10], NULL, &backDst);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(renderer, &rects[0]);
	if (phase > 1) {
		SDL_RenderFillRect(renderer, &rects[1]);
	}
	if (phase > 2) {
		SDL_RenderFillRect(renderer, &rects[2]);
		SDL_RenderFillRect(renderer, &rects[3]);
	}

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, &rects[4]);
	if (phase > 1) {
		SDL_RenderFillRect(renderer, &rects[5]);
	}
	if (phase > 2) {
		SDL_RenderFillRect(renderer, &rects[6]);
		SDL_RenderFillRect(renderer, &rects[7]);
	}

	SDL_SetRenderDrawColor(renderer, 255, 69, 128, 255);
	if (error1) {
		SDL_RenderFillRect(renderer, &errorRects[0]);
		SDL_Rect dst = { 600,125,190,30 };
		SDL_RenderCopy(renderer, textures[7], NULL, &dst);
	}
	if (error2) {
		SDL_RenderFillRect(renderer, &errorRects[1]);
		SDL_Rect dst = { 600,215,190,30 };
		SDL_RenderCopy(renderer, textures[8], NULL, &dst);
	}
	if (error3) {
		SDL_RenderFillRect(renderer, &errorRects[2]);
		SDL_Rect dst = { 600,395,190,30 };
		SDL_RenderCopy(renderer, textures[9], NULL, &dst);
	}

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	if (active && button == 1 && counter <= 35 && phase == 1) {
		SDL_Rect bl1 = { dstT1.x + dstT1.w + 2, dstT1.y + 4, 2, dstT1.h - 8 };
		SDL_RenderFillRect(renderer, &bl1);
	}
	else if (active && button == 2 && counter <= 35 && phase == 2) {
		SDL_Rect bl1 = { dstT2.x + dstT2.w + 2, dstT2.y + 4, 2, dstT2.h - 8 };
		SDL_RenderFillRect(renderer, &bl1);
	}
	else if (active && button == 3 && counter <= 35 && phase == 3) {
		SDL_Rect bl1 = { dstT3.x + dstT3.w + 2, dstT3.y + 4, 2, dstT3.h - 8 };
		SDL_RenderFillRect(renderer, &bl1);
	}
	else if (active && button == 4 && counter <= 35 && phase == 3) {
		SDL_Rect bl1 = { dstT4.x + dstT4.w + 2, dstT4.y + 4, 2, dstT4.h - 8 };
		SDL_RenderFillRect(renderer, &bl1);
	}

	if (searchActive || answerActive || passActive)
		SDL_SetRenderDrawColor(renderer, 70, 84, 254, 255);
	else
		SDL_SetRenderDrawColor(renderer, 66, 71, 74, 255);
	if (phase == 1)
		SDL_RenderFillRect(renderer, &rects[8]);
	if (phase == 2)
		SDL_RenderFillRect(renderer, &rects[9]);
	if (phase == 3)
		SDL_RenderFillRect(renderer, &rects[10]);

	SDL_Rect dst0 = { 290,0,300,100 };
	SDL_RenderCopy(renderer, textures[0], NULL, &dst0);
	SDL_Rect dst1 = { 320,85,60,30 };
	SDL_RenderCopy(renderer, textures[1], NULL, &dst1);
	if (phase > 1) {
		SDL_Rect dst3 = { 320,175,240,35 };
		SDL_RenderCopy(renderer, textures[3], NULL, &dst3);
	}
	if (phase > 2) {
		SDL_Rect dst3 = { 320,265,100,35 };
		SDL_RenderCopy(renderer, textures[5], NULL, &dst3);
		SDL_Rect dst4 = { 320,355,100,35 };
		SDL_RenderCopy(renderer, textures[6], NULL, &dst4);
	}

	if (phase == 1) {
		SDL_Rect dst2 = { 390,205,100,35 };
		SDL_RenderCopy(renderer, textures[2], NULL, &dst2);
	}
	else if (phase == 2) {
		SDL_Rect dst2 = { 390,285,100,35 };
		SDL_RenderCopy(renderer, textures[4], NULL, &dst2);
	}
	else if (phase == 3) {
		SDL_Rect dst2 = { 390,470,100,35 };
		SDL_RenderCopy(renderer, textures[4], NULL, &dst2);
	}

	SDL_RenderCopy(renderer, texts[0], NULL, &dstT1);
	SDL_RenderCopy(renderer, texts[1], NULL, &dstT2);
	SDL_RenderCopy(renderer, texts[2], NULL, &dstT3);
	SDL_RenderCopy(renderer, texts[3], NULL, &dstT4);

	SDL_RenderPresent(renderer);
}

void RecoverScreen::addRects() {
	// Input Background Rects
	rects.push_back(SDL_Rect{ 320,115,240,50 });
	rects.push_back(SDL_Rect{ 320,205,240,50 });
	rects.push_back(SDL_Rect{ 320,295,240,50 });
	rects.push_back(SDL_Rect{ 320,385,240,50 });
	//Input Foreground Rects
	rects.push_back(SDL_Rect{ 325,120,230,40 });
	rects.push_back(SDL_Rect{ 325,210,230,40 });
	rects.push_back(SDL_Rect{ 325,300,230,40 });
	rects.push_back(SDL_Rect{ 325,390,230,40 });

	//Change Screen Buttons
	rects.push_back(SDL_Rect{ 320,200,240,50 });
	rects.push_back(SDL_Rect{ 320,280,240,50 });
	rects.push_back(SDL_Rect{ 320,460,240,50 });

	//Error rects
	errorRects.push_back(SDL_Rect{ 580,120,230,40 });
	errorRects.push_back(SDL_Rect{ 580,210,230,40 });
	errorRects.push_back(SDL_Rect{ 580,390,230,40 });

	//Back Button
	rects.push_back(SDL_Rect{ 20,20,80,30 });
}

void RecoverScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = IMG_Load("Assets/Recover.png");
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Username", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Search", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, question.c_str(), { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Submit", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "New Password", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Repeat Password", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "User not found!", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Incorrect Answer", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Passwords don't match!", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Back", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, username.c_str(), { 50, 50, 50, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, secA.c_str(), { 50, 50, 50, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, newPass.c_str(), { 50, 50, 50, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, repPass.c_str(), { 50, 50, 50, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);
}

bool RecoverScreen::isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) {
	return (mouseX >= rect.x &&
		mouseX <= rect.x + rect.w &&
		mouseY >= rect.y &&
		mouseY <= rect.y + rect.h);
}

bool RecoverScreen::verifyUsername() {
	ifstream file("app_data/users.txt");
	string line;

	while (getline(file, line)) {
		vector<string> field = parseCSVLine(line);
		string u = field[1];
		if (username == u) {
			question = field[3];
			file.close();
			return true;
		}
	}
	file.close();
	return false;
}

bool RecoverScreen::verifyAnswer() {
	ifstream file("app_data/users.txt");
	string line;

	while (getline(file, line)) {
		vector<string> field = parseCSVLine(line);
		string u = field[1];
		if (u != username) {
			continue;
		}
		file.close();
		string a = field[4];
		for (int i = 0; i < a.length(); ++i) {
			a[i] = a[i] - 1;
		}
		string finalA;
		for (int i = a.length() - 1; i >= 0; --i) {
			finalA += a[i];
		}
		if (secA == finalA)
			return 1;
		else
			return 0;
	}
	return false;
}

vector<string> RecoverScreen::parseCSVLine(const string& line) {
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