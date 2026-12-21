
// Main Program
// Integration: Mariam

#include <iostream>
#include <string>
#include <limits>

#include "Song.h"
#include "Playlist.h"
#include "SongBST.h"
#include "PlaybackHistory.h"
#include "FileManager.h"

using namespace std;

const string FILE_NAME = "songs.txt";

void displayMenu() {
    cout << "\n========== AlgoRhythm ==========\n";
    cout << "1. View Playlist\n";
    cout << "2. Add New Song\n";
    cout << "3. Remove Song\n";
    cout << "4. Play Next Song\n";
    cout << "5. Play Previous Song\n";
    cout << "6. Playback History\n";
    cout << "7. Search for a Song\n";
    cout << "8. Play Song by ID\n";
    cout << "9. Shuffle Playlist\n";
    cout << "10. Undo\n";
    cout << "11. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    playlist myPlaylist;
    SongBST songTree;
    PlaybackHistory history;

    int loaded = loadSongs(myPlaylist, songTree, FILE_NAME);

    cout << "Welcome to AlgoRhythm!\n";
    cout << loaded << " song(s) loaded from file.\n";

    int choice = 0;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

        case 1:
            myPlaylist.display();
            break;

        case 2: {
            int id, duration;
            string name, artist;

            cout << "Enter Song ID: ";

            if (!(cin >> id)) {
                cout << "Invalid ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cout << "Enter Song Name: ";
            getline(cin >> ws, name);

            cout << "Enter Artist Name: ";
            getline(cin, artist);

            cout << "Enter Song Duration (seconds): ";

            if (!(cin >> duration)) {
                cout << "Invalid duration!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            if (id <= 0 || duration <= 0 ||
                name.empty() || artist.empty()) {
                cout << "Invalid song information!\n";
                break;
            }

            Song newSong(id, name, artist, duration);

            if (myPlaylist.addsong(newSong)) {
                songTree.insert(id, name, artist, duration);

                if (saveSongs(myPlaylist, FILE_NAME)) {
                    cout << "Song added and saved successfully!\n";
                }
                else {
                    cout << "Song added, but saving failed!\n";
                }
            }
            else {
                cout << "A song with this ID already exists!\n";
            }

            break;
        }

        case 3: {
            int id;

            cout << "Enter Song ID to remove: ";

            if (!(cin >> id)) {
                cout << "Invalid ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            if (id <= 0) {
                cout << "Invalid ID! ID must be positive.\n";
                break;
            }

            if (history.hasCurrentSong() &&
                history.currentSongId() == id) {
                cout << "Cannot remove the currently playing song.\n";
                break;
            }

            if (!myPlaylist.removeSong(id)) {
                cout << "Song not found!\n";
                break;
            }

            songTree.removeById(id);
            history.removeSong(id);

            if (saveSongs(myPlaylist, FILE_NAME)) {
                cout << "Song removed and file updated successfully!\n";
            }
            else {
                cout << "Song removed, but saving the file failed!\n";
            }

            break;
        }

        case 4: {
            if (myPlaylist.isEmpty()) {
                cout << "Playlist is empty!\n";
                break;
            }

            myPlaylist.next();

            Song currentSong;

            if (myPlaylist.getCurrent(currentSong)) {
                history.play(currentSong.songId);
            }

            break;
        }

        case 5:
            history.previous();

            if (history.hasCurrentSong()) {
                myPlaylist.playSong(history.currentSongId());
            }

            break;

        case 6:
            history.showHistory();
            break;

        case 7: {
            string name;

            cout << "Enter Song Name: ";
            getline(cin >> ws, name);

            if (name.empty()) {
                cout << "Song name cannot be empty!\n";
                break;
            }

            songTree.search(name);
            break;
        }

        case 8: {
            int id;

            cout << "Enter Song ID: ";

            if (!(cin >> id)) {
                cout << "Invalid ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            if (id <= 0) {
                cout << "Invalid ID! ID must be positive.\n";
                break;
            }

            if (myPlaylist.playSong(id)) {
                Song currentSong;

                if (myPlaylist.getCurrent(currentSong)) {
                    history.play(currentSong.songId);
                }

                cout << "Song is playing!\n";
            }
            else {
                cout << "Song not found!\n";
            }

            break;
        }

        case 9:
            if (myPlaylist.isEmpty()) {
                cout << "Playlist is empty!\n";
            }
            else {
                myPlaylist.shuffle();
                cout << "Playlist shuffled!\n";
            }
            break;

        case 10:
            history.undo();

            if (history.hasCurrentSong()) {
                myPlaylist.playSong(history.currentSongId());
            }

            break;

        case 11:
            if (saveSongs(myPlaylist, FILE_NAME)) {
                cout << "Songs saved successfully!\n";
            }
            else {
                cout << "Warning: Could not save songs!\n";
            }

            cout << "Thank you for using AlgoRhythm!\n";
            break;

        default:
            cout << "Invalid choice! Please choose from 1 to 11.\n";
        }

    } while (choice != 11);

    return 0;
}
