#ifndef EXPLORESCREEN_H
#define EXPLORESCREEN_H

#include "Screen.h"

class ExploreScreen : public Screen {
public:
	ExploreScreen(SDL_Renderer* renderer, TTF_Font* font);
	int handleEvent(SDL_Event e) override;
	void update(SDL_Renderer* renderer, TTF_Font* font) override;
	void render(SDL_Renderer* renderer) override;
	~ExploreScreen() override;
private:
	void makeTextures(SDL_Renderer* renderer, TTF_Font* font) override;
	void addRects() override;
	bool isMouseOverRect(int mouseX, int mouseY, SDL_Rect rect) override;
	void createSidebar(SDL_Renderer* renderer, TTF_Font* font);
	void createTopbar(SDL_Renderer* renderer, TTF_Font* font);
	void makeUserbar(SDL_Renderer* renderer, TTF_Font* font);
	void getCurrentUser();
	void loadPosts();
	vector<string> parsePostLine(const string& line);
	vector<string> parseCSVLine(const string& line);

	int selected;
	string currentUserID, currentUsername;

	vector<SDL_Rect> sidebarButtons;
	vector<SDL_Texture*> sidebarTexts;
	vector<SDL_Rect> topButtons;
	vector<SDL_Texture*> topTexts;
	vector<SDL_Rect> userbar;
	vector<SDL_Texture*> userbarTexts;
	vector<SDL_Texture*> postTexts;

	struct Node {
		string ID;
		string username;
		string likes;
		string caption;
		string src;
		string time;
		bool liked;

		Node* next;
		Node* prev;

		Node(string id, string user, string cap, string s, string like, string t)
			: ID(id), username(user), likes(like), caption(cap), src(s), time(t), liked(false), next(nullptr), prev(nullptr) {
		}
	};

	class LinkedList {
	public:
		LinkedList() : head(nullptr) {}

		void append(string id, string user, string cap, string s, string like, string t) {
			Node* newNode = new Node(id, user, cap, s, like, t);
			if (!head) {
				head = newNode;
				tail = newNode;
				return;
			}
			if (head == tail) {
				head->next = newNode;
				newNode->prev = head;
				tail = newNode;
				return;
			}
			tail->next = newNode;
			newNode->prev = tail;
			tail = newNode;
		}

		void clear() {
			Node* current = head;
			while (current) {
				Node* temp = current;
				current = current->next;
				delete temp;
			}
			head = nullptr;
			tail = nullptr;
		}

		void bubbleSortByLikes() {
			if (!head || !head->next) return;

			bool swapped;
			do {
				swapped = false;
				Node* current = head;
				while (current->next) {
					int likes1 = stoi(current->likes);
					int likes2 = stoi(current->next->likes);
					if (likes1 < likes2) {
						swap(current->ID, current->next->ID);
						swap(current->username, current->next->username);
						swap(current->caption, current->next->caption);
						swap(current->src, current->next->src);
						swap(current->likes, current->next->likes);
						swap(current->time, current->next->time);
						swap(current->liked, current->next->liked);

						swapped = true;
					}
					current = current->next;
				}
			} while (swapped);
		}

		void insertionSortByTimeDesc() {
			if (!head || !head->next) return;

			Node* sorted = nullptr;
			Node* current = head;

			while (current) {
				Node* next = current->next;

				current->prev = current->next = nullptr;

				if (!sorted || current->time > sorted->time) {
					current->next = sorted;
					if (sorted) sorted->prev = current;
					sorted = current;
				}
				else {
					Node* temp = sorted;
					while (temp->next && temp->next->time >= current->time) {
						temp = temp->next;
					}
					current->next = temp->next;
					if (temp->next) temp->next->prev = current;
					temp->next = current;
					current->prev = temp;
				}

				current = next;
			}

			head = sorted;
			tail = head;
			while (tail && tail->next)
				tail = tail->next;
		}

		void selectionSortByTimeAsc() {
			if (!head || !head->next) return;

			for (Node* i = head; i && i->next; i = i->next) {
				Node* minNode = i;

				for (Node* j = i->next; j; j = j->next) {
					if (j->time < minNode->time) {
						minNode = j;
					}
				}

				if (minNode != i) {
					swap(i->ID, minNode->ID);
					swap(i->username, minNode->username);
					swap(i->likes, minNode->likes);
					swap(i->caption, minNode->caption);
					swap(i->src, minNode->src);
					swap(i->time, minNode->time);
					swap(i->liked, minNode->liked);
				}
			}
		}

		void mergeSortByLikesAsc() {
			head = mergeSort(head);

			tail = head;
			if (!tail) return;
			while (tail->next)
				tail = tail->next;
		}

		Node* head;
		Node* tail;

	private:
		Node* split(Node* head) {
			Node* fast = head;
			Node* slow = head;

			while (fast->next && fast->next->next) {
				fast = fast->next->next;
				slow = slow->next;
			}

			Node* second = slow->next;
			slow->next = nullptr;
			if (second) second->prev = nullptr;

			return second;
		}
		Node* merge(Node* first, Node* second) {
			if (!first) return second;
			if (!second) return first;

			if (stoi(first->likes) <= stoi(second->likes)) {
				first->next = merge(first->next, second);
				if (first->next) first->next->prev = first;
				first->prev = nullptr;
				return first;
			}
			else {
				second->next = merge(first, second->next);
				if (second->next) second->next->prev = second;
				second->prev = nullptr;
				return second;
			}
		}
		Node* mergeSort(Node* node) {
			if (!node || !node->next)
				return node;

			Node* second = split(node);

			node = mergeSort(node);
			second = mergeSort(second);

			return merge(node, second);
		}
	};
	LinkedList postList;

	Node* current;
};

#endif