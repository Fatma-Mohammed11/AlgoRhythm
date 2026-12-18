// playbackHistory --> مسؤول عن التحكم في سجل تشغيل الأغاني

#include <bits/stdc++.h>
#include "Song.h"
using namespace std;
#define int long long
#define fast ios::sync_with_stdio(false); cin.tie(NULL);

struct Node { // stack using linked list

    int songId;
    Node* next;

    Node(int id, Node* n) { // when we create new node, we must determine id and pointer
        songId = id;
        next = n;
    }

};

struct Stack {

private:
    Node* head;
    int size;

public:
    Stack();
    ~Stack();
    void push(int id);
    int pop();
    int top() const;
    bool is_empty() const;
    void display() const;

    //
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    //

};

Stack::Stack() { // default constructor --> (initialize stack)

    head = nullptr;
    size = 0;

}

Stack::~Stack() { // destructor to delete all nodes at end

    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }

}

void Stack::push(int id) { // add element

    head = new Node(id, head);
    size++;

}

Song Stack::pop() { // delete element

    if (is_empty()) { // لازم نتاكد الاول ان ال stack فاضية ولا مش فاضية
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

Song Stack::top() const {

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
    for (Node* cur = head; cur != nullptr; cur = cur->next) cout << cur->songId << "\n";
}

signed main() {
    fast

}
