// source file for running functions

#include <iostream>
#include "PlayBack_History.h"
using namespace std;

Node::Node(int id, Node* n) { // overloaded constructor in PlaybackHistory.h
    songId = id;
    next = n;
}

Stack::Stack() { // Default constructor in PlaybackHistory.h
    head = nullptr;
    size = 0;
}

Stack::~Stack() { // Destructor in PlaybackHistory.h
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

    Node* tmp = head; // تحتفظ ب عنوان اول نود داخل بوينتر قبل ما نمسحه
    int id = tmp->songId; // تحتفظ ب رقم الاغنية داخل نس البوينتر قبل الحذف
    head = head->next; // head is top of stack --> بشاور علي النود اللي بعدها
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
