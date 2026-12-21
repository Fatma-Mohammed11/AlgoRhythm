#ifndef ALGORHYTHM_PLAYBACKHISTORY_H
#define ALGORHYTHM_PLAYBACKHISTORY_H

struct Node {

    int songId;
    Node* next;

    Node(int id, Node* n);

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
    [[nodiscard]] int top() const;
    [[nodiscard]] bool is_empty() const;
    void display() const;
    void clear();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

};

class PlaybackHistory {

private:
    Stack historyStack;
    Stack undoStack;

    int current;
    bool hasCurrent;

public:
    PlaybackHistory();

    void play(int songId);
    void showHistory() const;
    void previous();
    void undo();

};

#endif