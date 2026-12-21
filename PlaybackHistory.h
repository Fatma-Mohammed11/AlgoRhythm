
#ifndef ALGORHYTHM_PLAYBACKHISTORY_H
#define ALGORHYTHM_PLAYBACKHISTORY_H

struct Node {
    int songId;
    Node* next;

    Node(int id, Node* n);
};

class Stack {
private:
    Node* head;
    int size;

public:
    Stack();

    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(int id);
    int pop();
    int top() const;

    bool is_empty() const;

    void display() const;
    void clear();

    // Remove every occurrence of a song ID.
    void removeSong(int id);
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

    int currentSongId() const;
    bool hasCurrentSong() const;

    // Remove a deleted song from all playback records.
    void removeSong(int songId);
};

#endif
