#ifndef ALGORHYTHM_SONG_H
#define ALGORHYTHM_SONG_H
#include <string>
using namespace std;

struct Song {
    int songId;
    string songName;
    string artistName;
    Song* left;
    Song* right;
    int songDuration;
    Song (int songId , string songName, string artistName , int songDuration) {
        this->songId = songId;
        this->songName = songName;
        this->artistName = artistName;
        this->songDuration = songDuration;
        left = nullptr;
        right = nullptr;
    }

};

#endif
