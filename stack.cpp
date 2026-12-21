
// Stack implementation
// Original work: Malak
// Integrated and modified by: Mariam

#include <iostream>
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

void Stack::push(int id) {
    head = new Node(id, head);
    size++;
}

int Stack::pop() {
    if (is_empty()) {
        return -1;
    }

    Node* temp = head;
    int id = temp->songId;

    head = head->next;

    delete temp;
    size--;

    return id;
}

int Stack::top() const {
    if (is_empty()) {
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

    for (Node* current = head;
         current != nullptr;
         current = current->next) {
        cout << current->songId << "\n";
    }
}

void Stack::clear() {
    while (!is_empty()) {
        pop();
    }
}

// Removes all occurrences of a deleted song ID.
void Stack::removeSong(int id) {
    Stack tempStack;

    while (!is_empty()) {
        int currentId = pop();

        if (currentId != id) {
            tempStack.push(currentId);
        }
    }

    while (!tempStack.is_empty()) {
        push(tempStack.pop());
    }
}

Stack::~Stack() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    size = 0;
}
