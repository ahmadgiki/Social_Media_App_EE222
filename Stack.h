#ifndef STACK_H
#define STACK_H

struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

class Stack {
public:
    Stack();
    void push(int x);
    int pop();
    bool isEmpty();

    Node* top;
};

#endif