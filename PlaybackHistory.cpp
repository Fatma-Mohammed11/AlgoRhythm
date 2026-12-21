
// Playback History and Stack
// Original work: Malak
// Integrated and modified by: Mariam

#include <iostream>
#include "PlaybackHistory.h"

using namespace std;

PlaybackHistory::PlaybackHistory() {
    current = -1;
    hasCurrent = false;
}

void PlaybackHistory::play(int songId) {
    if (hasCurrent && current != songId) {
        historyStack.push(current);
    }

    current = songId;
    hasCurrent = true;

    // A new playback action clears the previous undo operation.
    undoStack.clear();
}

void PlaybackHistory::showHistory() const {
    cout << "Current Song: ";

    if (hasCurrent) {
        cout << current << "\n";
    }
    else {
        cout << "No song is playing\n";
    }

    cout << "Playback History:\n";
    historyStack.display();
}

void PlaybackHistory::previous() {
    if (!hasCurrent || historyStack.is_empty()) {
        cout << "No previous song!\n";
        return;
    }

    undoStack.push(current);
    current = historyStack.pop();

    cout << "Playing previous song: "
         << current << "\n";
}

void PlaybackHistory::undo() {
    if (!hasCurrent || undoStack.is_empty()) {
        cout << "Nothing to undo!\n";
        return;
    }

    historyStack.push(current);
    current = undoStack.pop();

    cout << "Undo: Playing song "
         << current << "\n";
}

int PlaybackHistory::currentSongId() const {
    return current;
}

bool PlaybackHistory::hasCurrentSong() const {
    return hasCurrent;
}

// Removes a deleted song from the current state and both stacks.
void PlaybackHistory::removeSong(int songId) {
    historyStack.removeSong(songId);
    undoStack.removeSong(songId);

    if (hasCurrent && current == songId) {
        if (!historyStack.is_empty()) {
            current = historyStack.pop();
            undoStack.clear();

            cout << "Current song was deleted. "
                 << "Returned to song "
                 << current << "\n";
        }
        else {
            current = -1;
            hasCurrent = false;
            undoStack.clear();

            cout << "Current song was deleted. "
                 << "No song is currently selected.\n";
        }
    }
}
