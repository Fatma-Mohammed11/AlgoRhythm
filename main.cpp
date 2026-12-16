
#include <iostream>
#include "InputHandler.h"

using namespace std;

void displayMenu() {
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

int main() {
    int choice;

    do {
        displayMenu();

        choice = readMenuChoice(1, 9);

        switch (choice) {
            case 1:
                cout << "Opening Playlist...\n";
                break;

            case 2:
                cout << "Adding a new song...\n";
                break;

            case 3:
                cout << "Removing a song...\n";
                break;

            case 4:
                cout << "Playing next song...\n";
                break;

            case 5:
                cout << "Playing previous song...\n";
                break;

            case 6:
                cout << "Opening Playback History...\n";
                break;

            case 7:
                cout << "Searching for a song...\n";
                break;

            case 8:
                cout << "Saving data...\n";
                break;

            case 9:
                cout << "Thank you for using AlgoRhythm!\n";
                break;
        }

    } while (choice != 9);

    return 0;
}
