#ifndef ALGORHYTHM_PLAYLIST_H
#define ALGORHYTHM_PLAYLIST_H

#include <vector>
#include "Song.h"

struct Dnode;

class playlist {
private:
    Dnode* head;
    Dnode* current;

public:
    playlist();
    ~playlist();

    playlist(const playlist&) = delete;
    playlist& operator=(const playlist&) = delete;

    bool addsong(Song song);
    void display();
    void next();
    void previous();
    bool removeSong(int id);
    bool getCurrent(Song& s);
    std::vector<Song> getSongs();
    bool isEmpty();
    bool playSong(int id);
    void shuffle();
};

#endif