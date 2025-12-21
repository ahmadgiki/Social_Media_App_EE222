#ifndef LOGINSCREEN_H
#define LOGINSCREEN_H

#include "Screen.h"

class LoginScreen : public Screen {
public:
    LoginScreen(SDL_Renderer* renderer, TTF_Font* font);
    int handleEvent(SDL_Event e);
    void update(SDL_Renderer* renderer, TTF_Font* font) override;
    void render(SDL_Renderer* renderer) override;
    void addRects() override;
    void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
    bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) override;
    ~LoginScreen() override;
private:
    vector<SDL_Texture*> texts;
    string cursorState;
    bool active, mouseClicked, logActive, verU, verP;
    int button, counter;
    string username, password;
    SDL_Rect dstT1 = { 328,262,0,35 };
    SDL_Rect dstT2 = { 328,352,0,35 };

    vector<string> parseCSVLine(const string& line);

    struct Node {
        string username;
        string password;
        string userID;
        Node* next;

        Node(string u, string p, string ID) : username(u), password(p), userID(ID), next(nullptr) {}
    };

    class HashTable {
    private:
        static const int SIZE = 101;
        Node* table[SIZE];

        int hashFunc(const string& key) {
            int hash = 0;
            for (char c : key)
                hash = (hash * 31 + c) % SIZE;
            return hash;
        }

    public:
        HashTable() {
            for (int i = 0; i < SIZE; i++)
                table[i] = nullptr;
        }

        string encrypt(const string& s) {
            string r;
            for (int i = s.length() - 1; i >= 0; --i)
                r += s[i];

            for (char& c : r)
                c = c + 1;

            return r;
        }

        string decrypt(const string& s) {
            string r = s;
            for (char& c : r)
                c = c - 1;

            reverse(r.begin(), r.end());
            return r;
        }

        void insert(string username, string encPassword, string ID) {
            int idx = hashFunc(username);
            Node* n = new Node(username, encPassword, ID);
            n->next = table[idx];
            table[idx] = n;
        }

        bool checkLogin(string username, string enteredPassword) {
            int idx = hashFunc(username);
            Node* curr = table[idx];

            while (curr) {
                if (curr->username == username) {
                    string decrypted = decrypt(curr->password);
                    bool stat = decrypted == enteredPassword;
                    if (stat) {
                        ofstream file("app_data/currentsession.txt");
                        file << curr->userID << "," << username;
                        file.close();
                        return true;
                    }
                    return false;
                }
                curr = curr->next;
            }
            return false;
        }
    };

    void loadUsers(HashTable& ht);
    HashTable users;
};

#endif