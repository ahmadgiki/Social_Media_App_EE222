#ifndef SEARCHSCREEN_H
#define SEARCHSCREEN_H

#include "Screen.h"

class SearchScreen : public Screen {
public:
    SearchScreen(SDL_Renderer* renderer, TTF_Font* font);
    int handleEvent(SDL_Event e);
    void update(SDL_Renderer* renderer, TTF_Font* font) override;
    void render(SDL_Renderer* renderer) override;
    void addRects() override;
    void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
    bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) override;
    ~SearchScreen() override;
private:
    void createSidebar(SDL_Renderer* renderer, TTF_Font* font);
    void getInfo();
    void makeFT(SDL_Renderer* renderer, TTF_Font* font);
    vector<SDL_Texture*> FT;
    vector<SDL_Rect> sidebarButtons;
    vector<SDL_Texture*> sidebarTexts;
    string cursorState;

    bool active, found, made;
    int counter, posts;
    string username, id;
    SDL_Rect dstUsername = { 453, 104, 0, 42 };
    SDL_Rect dstInfo = { 453, 300, 50, 42 };

    vector<string> parseCSVLine(const string& line);
    vector<string> parsePostLine(const string& line);
};

#endif