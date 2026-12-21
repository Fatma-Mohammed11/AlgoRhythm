
#ifndef ALGORHYTHM_FILEMANAGER_H
#define ALGORHYTHM_FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

#include "Song.h"
#include "Playlist.h"
#include "SongBST.h"

using namespace std;

inline bool saveSongs(const playlist& myPlaylist,
                      const string& filename) {
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        cout << "Error: Could not open file for saving!\n";
        return false;
    }

    int count = myPlaylist.getCount();

    for (int i = 0; i < count; i++) {
        Song song;

        if (myPlaylist.getSongAt(i, song)) {
            outFile << song.songId << " "
                    << quoted(song.songName) << " "
                    << quoted(song.artistName) << " "
                    << song.songDuration << "\n";
        }
    }

    if (!outFile.good()) {
        cout << "Error: Failed while writing to file!\n";
        outFile.close();
        return false;
    }

    outFile.close();
    return true;
}

inline int loadSongs(playlist& myPlaylist,
                     SongBST& songTree,
                     const string& filename) {
    ifstream inFile(filename);

    if (!inFile.is_open()) {
        return 0;
    }

    int id, duration;
    int loadedCount = 0;
    string name, artist;

    while (inFile >> id >> quoted(name)
                  >> quoted(artist) >> duration) {

        if (id <= 0 || duration <= 0 ||
            name.empty() || artist.empty()) {
            continue;
        }

        Song newSong(id, name, artist, duration);

        if (myPlaylist.addsong(newSong)) {
            songTree.insert(id, name, artist, duration);
            loadedCount++;
        }
    }

    inFile.close();
    return loadedCount;
}

#endif
