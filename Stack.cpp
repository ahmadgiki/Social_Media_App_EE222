#include "Stack.h"

Stack::Stack() {
}

void Stack::push(int x) {
	Node* newNode = new Node(x);
	if (!top)
		top = newNode;
	else {
		newNode->next = top;
		top = newNode;
	}
}

int Stack::pop() {
	if (isEmpty())
		return 0;

	int val = top->data;
	Node* temp = top;
	top = top->next;
	delete temp;

	return val;
}

bool Stack::isEmpty() {
	return (top == nullptr ? true : false);
}