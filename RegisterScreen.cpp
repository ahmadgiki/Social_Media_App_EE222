#include "RegisterScreen.h"

RegisterScreen::RegisterScreen(SDL_Renderer* renderer, TTF_Font* font) {
	addRects();
	makeTextures(renderer, font);
	ibeam = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_IBEAM);
	hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
	arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
	cursorState = "arrow";
	active = regActive = verU = verP = 0;
	button = 1;
	username = "";
	password = "";
	mouseClicked = 0;
	counter = 0;
}
RegisterScreen::~RegisterScreen() {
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

int RegisterScreen::handleEvent(SDL_Event e) {
	if (e.type == SDL_TEXTINPUT) {
		if (active && button == 1 && e.text.text[0] != ' ') {
			username += e.text.text;
			if (dstT1.w < 220)
				dstT1.w += 10;
		}
		else if (active && button == 2 && e.text.text[0] != ' ') {
			password += e.text.text;
			if (dstT2.w < 220)
				dstT2.w += 10;
		}
		else if (active && button == 3 && e.text.text[0] != ' ') {
			passwordRep += e.text.text;
			if (dstT3.w < 220)
				dstT3.w += 10;
		}
		else if (active && button == 4) {
			secQ += e.text.text;
			if (dstT4.w < 220)
				dstT4.w += 10;
		}
		else if (active && button == 5) {
			secA += e.text.text;
			if (dstT5.w < 220)
				dstT5.w += 10;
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
			if (active && button == 3 && dstT3.w > 0) {
				if (passwordRep.length() <= 22)
					dstT3.w -= 10;
				passwordRep.pop_back();
			}
			if (active && button == 4 && dstT4.w > 0) {
				if (secQ.length() <= 22)
					dstT4.w -= 10;
				secQ.pop_back();
			}
			if (active && button == 5 && dstT5.w > 0) {
				if (secA.length() <= 22)
					dstT5.w -= 10;
				secA.pop_back();
			}
		}
	}
	if (e.type == SDL_MOUSEBUTTONDOWN) {
		int mx = e.button.x;
		int my = e.button.y;

		if (isMouseOverRect(mx, my, rects[5])) {
			active = 1;
			button = 1;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[6])) {
			active = 1;
			button = 2;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[7])) {
			active = 1;
			button = 3;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[8])) {
			active = 1;
			button = 4;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[9])) {
			active = 1;
			button = 5;
			counter = 70;
		}
		else if (isMouseOverRect(mx, my, rects[10])) {
			return 0;
		}
		else {
			active = 0;
		}

		if (isMouseOverRect(mx, my, rects[11]) && regActive) {
			verifyInfo();
			if (!verU && !verP) {
				ofstream file("app_data/users.txt", ios::app);

				bool duplicateID;
				string strNum;
				do {
					duplicateID = false;
					random_device rd;
					mt19937 gen(rd());
					uniform_int_distribution<> dist(0, 999999);
					int num = dist(gen);
					ostringstream ss;
					ss << setw(6) << setfill('0') << num;
					strNum = ss.str();

					string line;
					ifstream file2("app_data/users.txt");
					while (getline(file2, line)) {
						vector<string> field = parseCSVLine(line);
						if ("#" + strNum == field[0]) {
							duplicateID = true;
							break;
						}
					}
					file2.close();
				} while (duplicateID);

				string pass;
				for (int i = password.length() - 1; i >= 0; --i) {
					pass += password[i];
				}
				for (int i = 0; i <= pass.length() - 1; ++i) {
					pass[i] = pass[i] + 1;
				}
				string ans;
				for (int i = secA.length() - 1; i >= 0; --i) {
					ans += secA[i];
				}
				for (int i = 0; i <= ans.length() - 1; ++i) {
					ans[i] = ans[i] + 1;
				}

				file << "#" << strNum << "," << username << "," << pass << ",\"" << secQ << "\",\"" << ans << "\"\n";
				file.close();

				return 0;
			}
		}
	}
	return 1;
}

void RegisterScreen::update(SDL_Renderer* renderer, TTF_Font* font) {
	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	if (active && counter > 0) {
		counter--;
	}
	else if (active && counter == 0) {
		counter = 70;
	}

	if (username != "" && password != "" && passwordRep != "" && secQ != "" && secA != "") {
		regActive = true;
	}
	else {
		regActive = false;
	}

	if (isMouseOverRect(mouseX, mouseY, rects[5]) || isMouseOverRect(mouseX, mouseY, rects[6])
		|| isMouseOverRect(mouseX, mouseY, rects[7]) || isMouseOverRect(mouseX, mouseY, rects[8])
		|| isMouseOverRect(mouseX, mouseY, rects[9])) {
		if (cursorState != "ibeam") {
			cursorState = "ibeam";
			SDL_SetCursor(ibeam);
		}
	}
	else if (isMouseOverRect(mouseX, mouseY, rects[10]) || (isMouseOverRect(mouseX, mouseY, rects[11]) && regActive)) {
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
		else if (button == 2) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, password.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[1] = texture;
		}
		else if (button == 3) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, passwordRep.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[2] = texture;
		}
		else if (button == 4) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, secQ.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[3] = texture;
		}
		else if (button == 5) {
			SDL_Surface* surface = TTF_RenderText_Blended(font, secA.c_str(), { 0, 0, 0, 255 });
			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_FreeSurface(surface);
			texts[4] = texture;
		}
	}
}

void RegisterScreen::render(SDL_Renderer* renderer) {

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(renderer, &rects[0]);
	SDL_RenderFillRect(renderer, &rects[1]);
	SDL_RenderFillRect(renderer, &rects[2]);
	SDL_RenderFillRect(renderer, &rects[3]);
	SDL_RenderFillRect(renderer, &rects[4]);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, &rects[5]);
	SDL_RenderFillRect(renderer, &rects[6]);
	SDL_RenderFillRect(renderer, &rects[7]);
	SDL_RenderFillRect(renderer, &rects[8]);
	SDL_RenderFillRect(renderer, &rects[9]);

	if (!regActive)
		SDL_SetRenderDrawColor(renderer, 66, 71, 74, 255);
	else
		SDL_SetRenderDrawColor(renderer, 70, 84, 254, 255);
	SDL_RenderFillRect(renderer, &rects[11]);

	SDL_SetRenderDrawColor(renderer, 255, 69, 128, 255);
	if (verU) {
		SDL_RenderFillRect(renderer, &rects[12]);
		SDL_Rect dest = { 590,125,210,30 };
		SDL_RenderCopy(renderer, textures[9], NULL, &dest);
	}
	if (verP) {
		SDL_RenderFillRect(renderer, &rects[13]);
		SDL_Rect dest = { 590,285,210,30 };
		SDL_RenderCopy(renderer, textures[10], NULL, &dest);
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
	if (active && button == 3 && counter <= 35) {
		SDL_Rect bl3 = { dstT3.x + dstT3.w + 2, dstT3.y + 4, 2, dstT3.h - 8 };
		SDL_RenderFillRect(renderer, &bl3);
	}
	if (active && button == 4 && counter <= 35) {
		SDL_Rect bl4 = { dstT4.x + dstT4.w + 2, dstT4.y + 4, 2, dstT4.h - 8 };
		SDL_RenderFillRect(renderer, &bl4);
	}
	if (active && button == 5 && counter <= 35) {
		SDL_Rect bl5 = { dstT5.x + dstT5.w + 2, dstT5.y + 4, 2, dstT5.h - 8 };
		SDL_RenderFillRect(renderer, &bl5);
	}

	SDL_Rect dst1 = { 320,85,60,30 };
	SDL_RenderCopy(renderer, textures[1], NULL, &dst1);
	SDL_Rect dst2 = { 320,168,60,30 };
	SDL_RenderCopy(renderer, textures[2], NULL, &dst2);
	SDL_Rect dst0 = { 290,0,300,100 };
	SDL_RenderCopy(renderer, textures[0], NULL, &dst0);
	SDL_Rect dst3 = { 320,555,180,30 };
	SDL_RenderCopy(renderer, textures[3], NULL, &dst3);
	SDL_Rect dst4 = { 510,558,55,25 };
	SDL_RenderCopy(renderer, textures[4], NULL, &dst4);
	SDL_Rect dst5 = { 320,251,90,25 };
	SDL_RenderCopy(renderer, textures[5], NULL, &dst5);
	SDL_Rect dst6 = { 320,330,90,25 };
	SDL_RenderCopy(renderer, textures[6], NULL, &dst6);
	SDL_Rect dst7 = { 320,413,55,25 };
	SDL_RenderCopy(renderer, textures[7], NULL, &dst7);
	SDL_Rect dst8 = { 390,508,100,35 };
	SDL_RenderCopy(renderer, textures[8], NULL, &dst8);

	SDL_RenderCopy(renderer, texts[0], NULL, &dstT1);
	SDL_RenderCopy(renderer, texts[1], NULL, &dstT2);
	SDL_RenderCopy(renderer, texts[2], NULL, &dstT3);
	SDL_RenderCopy(renderer, texts[3], NULL, &dstT4);
	SDL_RenderCopy(renderer, texts[4], NULL, &dstT5);

	SDL_RenderPresent(renderer);

}

void RegisterScreen::addRects() {
	//Input Rects BackGround
	rects.push_back(SDL_Rect{ 320,115,240,50 });
	rects.push_back(SDL_Rect{ 320,195,240,50 });
	rects.push_back(SDL_Rect{ 320,275,240,50 });
	rects.push_back(SDL_Rect{ 320,355,240,50 });
	rects.push_back(SDL_Rect{ 320,435,240,50 });
	//Input Rects ForeGround
	rects.push_back(SDL_Rect{ 325,120,230,40 });
	rects.push_back(SDL_Rect{ 325,200,230,40 });
	rects.push_back(SDL_Rect{ 325,280,230,40 });
	rects.push_back(SDL_Rect{ 325,360,230,40 });
	rects.push_back(SDL_Rect{ 325,440,230,40 });

	//Screen Change Rects
	rects.push_back(SDL_Rect{ 510,562,55,20 }); // Login
	rects.push_back(SDL_Rect{ 320,500,240,50 }); // Register

	//Error Rects
	rects.push_back(SDL_Rect{ 580,120,230,40 }); // Username Taken
	rects.push_back(SDL_Rect{ 580,280,230,40 }); // Passwords don't match
}

void RegisterScreen::makeTextures(SDL_Renderer* renderer, TTF_Font* font) {
	SDL_Surface* surface;
	SDL_Texture* texture;

	surface = IMG_Load("Assets/Register.png");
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

	surface = TTF_RenderText_Blended(font, "Already have an account?", { 0, 0, 0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Login", { 5, 95, 150, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Repeat Password", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Security Question", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Answer", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Regsiter", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Username already taken!!", { 0,0,0, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	textures.push_back(texture);

	surface = TTF_RenderText_Blended(font, "Passwords don't match!", { 0,0,0, 255 });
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

	surface = TTF_RenderText_Blended(font, passwordRep.c_str(), { 20, 20, 20, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, secQ.c_str(), { 20, 20, 20, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

	surface = TTF_RenderText_Blended(font, secA.c_str(), { 20, 20, 20, 255 });
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	texts.push_back(texture);

}

bool RegisterScreen::isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) {
	return (mouseX >= rect.x &&
		mouseX <= rect.x + rect.w &&
		mouseY >= rect.y &&
		mouseY <= rect.y + rect.h);
}

void RegisterScreen::verifyInfo() {
	string line;
	ifstream file("app_data/users.txt");
	verU = verP = 0;
	while (getline(file, line)) {
		vector<string> fields = parseCSVLine(line);
		string userID = fields[0];
		string name = fields[1];
		string pass = fields[2];
		string secQuest = fields[3];
		string answer = fields[4];

		if (username == name) {
			verU = 1;
			break;
		}
	}
	file.close();
	if (password != passwordRep) {
		verP = 1;
	}
}

vector<string> RegisterScreen::parseCSVLine(const string& line) {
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