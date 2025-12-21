#ifndef RECOVERSCREEN_H
#define RECOVERSCREEN_H

#include "Screen.h"

class RecoverScreen : public Screen {
public:
    RecoverScreen(SDL_Renderer* renderer, TTF_Font* font);
    int handleEvent(SDL_Event e);
    void update(SDL_Renderer* renderer, TTF_Font* font) override;
    void render(SDL_Renderer* renderer) override;
    void addRects() override;
    void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
    bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) override;
    ~RecoverScreen() override;
private:
    vector<SDL_Rect> errorRects;
    vector<SDL_Texture*> texts;

    string cursorState;
    bool active, searchActive, answerActive, passActive, error1, error2, error3;
    int button, counter, phase;
    string username, secA, newPass, repPass;
    string userID, question;
    SDL_Rect dstT1 = { 328,120,0,35 };
    SDL_Rect dstT2 = { 328,210,0,35 };
    SDL_Rect dstT3 = { 328,300,0,35 };
    SDL_Rect dstT4 = { 328,390,0,35 };

    vector<string> parseCSVLine(const string& line);
    bool verifyUsername();
    bool verifyAnswer();
};

#endif