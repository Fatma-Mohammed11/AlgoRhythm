#include "PlaybackHistory.h"
#include <iostream>
using namespace std;

PlaybackHistory::PlaybackHistory() {
    current = -1;
    hasCurrent = false;
}

void PlaybackHistory::play(int songId) {

    if (hasCurrent) {
        historyStack.push(current);
    }

    current = songId;
    hasCurrent = true;

    undoStack.clear();
}

void PlaybackHistory::showHistory() const {

    cout << "Current Song: ";

    if (hasCurrent)
        cout << current << "\n";
    else
        cout << "No song is playing\n";

    cout << "Playback History:\n";
    historyStack.display();

}

void PlaybackHistory::previous() {

    if (historyStack.is_empty()) {
        cout << "No previous song!\n";
        return;
    }

    undoStack.push(current);

    current = historyStack.pop();
    hasCurrent = true;

    cout << "Playing previous song: " << current << "\n";
}

void PlaybackHistory::undo() {

    if (undoStack.is_empty()) {
        cout << "Nothing to undo!\n";
        return;
    }

    historyStack.push(current);

    current = undoStack.pop();

    cout << "Undo: Playing song " << current << "\n";
}