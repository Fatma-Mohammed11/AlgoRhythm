#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "Song.h"

// One node of the playlist: a song plus links to its neighbours.
struct Dnode {
    Song song;
    Dnode* next;
    Dnode* prev;

    Dnode(Song s) : song(s), next(nullptr), prev(nullptr) {}
};
typedef Dnode* nodeptr;

// Playlist = circular doubly linked list.
// head    : first song of the playlist
// current : song playing now
class playlist {
private:
    Dnode* head;
    Dnode* current;

    nodeptr findNode(int id) const;     // node with this ID, or nullptr

public:
    playlist();
    ~playlist();

    // copying is disabled: two playlists would delete the same nodes
    playlist(const playlist&) = delete;
    playlist& operator=(const playlist&) = delete;

    bool addsong(Song song);            // false if the ID already exists
    bool removeSong(int id);            // false if not found
    bool playSong(int id);              // false if not found

    void next();                        // wraps from last to first
    void previous();                    // wraps from first to last
    void display() const;
    void shuffle();                     // keeps the playing song

    bool getCurrent(Song& s) const;     // false if the playlist is empty
    int getCount() const;
    bool getSongAt(int index, Song& out) const;   // index 0 = first song
    Song* getSongs() const;             // all songs in order; caller must delete[]
    bool isEmpty() const;
};

#endif
