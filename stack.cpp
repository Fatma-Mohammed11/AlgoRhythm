#include <bits/stdc++.h>
#include "PlaybackHistory.h"
using namespace std;

Node::Node(int id, Node* n) {
    songId = id;
    next = n;
}

Stack::Stack() {
    head = nullptr;
    size = 0;
}

Stack::~Stack() {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void Stack::push(int id) {
    head = new Node(id, head);
    size++;
}

int Stack::pop() {
    if (is_empty()) {
        cout << "Stack is empty!\n";
        return -1;
    }

    Node* tmp = head;
    int id = tmp->songId;
    head = head->next;
    delete tmp;
    size--;
    return id;
}

int Stack::top() const {
    if (is_empty()) {
        cout << "Stack is empty!\n";
        return -1;
    }

    return head->songId;
}

bool Stack::is_empty() const {
    return head == nullptr;
}

void Stack::display() const {
    if (is_empty()) {
        cout << "(empty)\n";
        return;
    }

    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        cout << cur->songId << "\n";
    }
}

void Stack::clear() {
    while (!is_empty()) {
        pop();
    }
}
