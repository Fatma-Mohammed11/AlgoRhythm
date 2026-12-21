
#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "Song.h"

// One node of the playlist
struct Dnode {
    Song song;
    Dnode* next;
    Dnode* prev;

    Dnode(Song s)
        : song(s), next(nullptr), prev(nullptr) {
    }
};

typedef Dnode* nodeptr;

// Circular Doubly Linked List
class playlist {

private:
    Dnode* head;
    Dnode* current;

    nodeptr findNode(int id) const;

public:
    playlist();
    ~playlist();

    // Disable copying
    playlist(const playlist&) = delete;
    playlist& operator=(const playlist&) = delete;

    bool addsong(Song song);
    bool removeSong(int id);
    bool playSong(int id);

    void next();
    void previous();
    void display() const;
    void shuffle();

    bool getCurrent(Song& s) const;
    int getCount() const;
    bool getSongAt(int index, Song& out) const;
    bool isEmpty() const;
};

#endif
