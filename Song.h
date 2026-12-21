#ifndef ALGORHYTHM_SONG_H
#define ALGORHYTHM_SONG_H

#include <string>

struct Song {
    int songId;
    std::string songName;
    std::string artistName;
    int songDuration;

    Song(int songId, std::string songName,
         std::string artistName, int songDuration) {

        this->songId = songId;
        this->songName = songName;
        this->artistName = artistName;
        this->songDuration = songDuration;
    }
};

#endif
