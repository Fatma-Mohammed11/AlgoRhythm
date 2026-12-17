#include <iostream>
#include <string>
#include <limits>
#include "InputHandler.h"
#include "Playlist.h"

using namespace std;

void displayMenu()
{
    cout << "\n";
    cout << "========================================\n";
    cout << "              AlgoRhythm\n";
    cout << "          MUSIC PLAYER SYSTEM\n";
    cout << "========================================\n";
    cout << "  [1] View Playlist\n";
    cout << "  [2] Add New Song\n";
    cout << "  [3] Remove Song\n";
    cout << "  [4] Play Next Song\n";
    cout << "  [5] Play Previous Song\n";
    cout << "  [6] Playback History\n";
    cout << "  [7] Search for a Song\n";
    cout << "  [8] Save Data\n";
    cout << "  [9] Exit\n";
    cout << "----------------------------------------\n";
}

int main()
{
    playlist myPlaylist;
    int choice;

    do
    {
        displayMenu();
        choice = readMenuChoice(1, 9);

        switch (choice)
        {
        case 1:
            if (myPlaylist.isEmpty())
            {
                cout << "Playlist is empty.\n";
            }
            else
            {
                myPlaylist.display();
            }
            break;

        case 2:
        {
            int id;
            int duration;
            string name, artist;

            cout << "Enter song ID: ";
            if (!(cin >> id))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter song name: ";
            getline(cin, name);

            cout << "Enter artist name: ";
            getline(cin, artist);

            cout << "Enter duration in seconds: ";
            if (!(cin >> duration))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid duration.\n";
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (id <= 0 || duration <= 0 ||
                name.empty() || artist.empty())
            {
                cout << "Invalid song data.\n";
                break;
            }

            Song s(id, name, artist, duration);

            if (myPlaylist.addsong(s))
            {
                cout << "Song added successfully.\n";
            }
            else
            {
                cout << "Could not add song.\n";
            }
            break;
        }

        case 3:
        {
            int id;

            cout << "Enter song ID to remove: ";
            if (!(cin >> id))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (myPlaylist.removeSong(id))
            {
                cout << "Song removed successfully.\n";
            }
            else
            {
                cout << "Song not found.\n";
            }
            break;
        }

        case 4:
            if (myPlaylist.isEmpty())
            {
                cout << "Playlist is empty.\n";
            }
            else
            {
                myPlaylist.next();
            }
            break;

        case 5:
            if (myPlaylist.isEmpty())
            {
                cout << "Playlist is empty.\n";
            }
            else
            {
                myPlaylist.previous();
            }
            break;

        case 6:
        case 7:
        case 8:
            cout << "Feature not implemented yet.\n";
            break;

        case 9:
            cout << "Thank you for using AlgoRhythm!\n";
            break;
        }

    } while (choice != 9);

    return 0;
}