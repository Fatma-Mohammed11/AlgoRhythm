
#ifndef ALGORHYTHM_SONG_H
#define ALGORHYTHM_SONG_H

#include <string>

using namespace std;

struct Song {
    int songId;
    string songName;
    string artistName;
    int songDuration;

    // Default Constructor
    Song()
        : songId(0),
          songName(""),
          artistName(""),
          songDuration(0) {
    }

    // Parameterized Constructor
    Song(int songId, string songName,
         string artistName, int songDuration) {

        this->songId = songId;
        this->songName = songName;
        this->artistName = artistName;
        this->songDuration = songDuration;
    }
};

#endif
