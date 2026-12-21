
#include "Playlist.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Returns the node with this ID
nodeptr playlist::findNode(int id) const {

    if (head == nullptr)
        return nullptr;

    nodeptr p = head;

    do {
        if (p->song.songId == id)
            return p;

        p = p->next;

    } while (p != head);

    return nullptr;
}

// Constructor
playlist::playlist() {
    head = nullptr;
    current = nullptr;
}

// Destructor
playlist::~playlist() {

    while (head != nullptr) {
        removeSong(head->song.songId);
    }
}

// Add a song
bool playlist::addsong(Song song) {

    if (findNode(song.songId) != nullptr)
        return false;

    nodeptr newsong = new Dnode(song);

    if (head == nullptr) {

        head = newsong;
        current = newsong;

        newsong->next = newsong;
        newsong->prev = newsong;
    }
    else {

        nodeptr tail = head->prev;

        newsong->prev = tail;
        newsong->next = head;

        tail->next = newsong;
        head->prev = newsong;
    }

    return true;
}

// Remove a song
bool playlist::removeSong(int id) {

    nodeptr target = findNode(id);

    if (target == nullptr)
        return false;

    if (target->next == target) {

        head = nullptr;
        current = nullptr;
    }
    else {

        target->prev->next = target->next;
        target->next->prev = target->prev;

        if (target == head)
            head = target->next;

        if (target == current)
            current = target->next;
    }

    delete target;

    return true;
}

// Play a specific song
bool playlist::playSong(int id) {

    nodeptr target = findNode(id);

    if (target == nullptr)
        return false;

    current = target;

    return true;
}

// Play next song
void playlist::next() {

    if (head == nullptr) {

        std::cout << "Playlist is empty" << std::endl;
        return;
    }

    current = current->next;

    std::cout << "Now playing: "
              << current->song.songName << std::endl;
}

// Play previous song
void playlist::previous() {

    if (head == nullptr) {

        std::cout << "Playlist is empty" << std::endl;
        return;
    }

    current = current->prev;

    std::cout << "Now playing: "
              << current->song.songName << std::endl;
}

// Display playlist
void playlist::display() const {

    if (head == nullptr) {

        std::cout << "No songs added yet" << std::endl;
        return;
    }

    int counter = 0;
    nodeptr p = head;

    do {

        counter++;

        int sec = p->song.songDuration;

        std::cout << counter << ". "
                  << p->song.songName
                  << " - "
                  << p->song.artistName
                  << " ("
                  << sec / 60 << ":"
                  << (sec % 60 < 10 ? "0" : "")
                  << sec % 60
                  << ") [ID "
                  << p->song.songId
                  << "]"
                  << std::endl;

        p = p->next;

    } while (p != head);
}

// Get current song
bool playlist::getCurrent(Song& s) const {

    if (current == nullptr)
        return false;

    s = current->song;

    return true;
}

// Get number of songs
int playlist::getCount() const {

    if (head == nullptr)
        return 0;

    int count = 0;
    nodeptr p = head;

    do {

        count++;
        p = p->next;

    } while (p != head);

    return count;
}

// Get song at a specific index
bool playlist::getSongAt(int index, Song& out) const {

    if (head == nullptr || index < 0)
        return false;

    nodeptr p = head;

    for (int i = 0; i < index; i++) {

        p = p->next;

        if (p == head)
            return false;
    }

    out = p->song;

    return true;
}

// Check if playlist is empty
bool playlist::isEmpty() const {
    return head == nullptr;
}

// Shuffle playlist
void playlist::shuffle() {

    int count = getCount();

    if (count < 2)
        return;

    static bool seeded = false;

    if (!seeded) {
        srand(time(0));
        seeded = true;
    }

    // Store node pointers in a dynamic array
    nodeptr* arr = new nodeptr[count];

    nodeptr p = head;

    for (int i = 0; i < count; i++) {

        arr[i] = p;
        p = p->next;
    }

    // Shuffle the array
    for (int i = count - 1; i > 0; i--) {

        int j = rand() % (i + 1);

        nodeptr temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Relink nodes in the new order
    for (int i = 0; i < count; i++) {

        arr[i]->next = arr[(i + 1) % count];

        arr[i]->prev =
            arr[(i - 1 + count) % count];
    }

    head = arr[0];

    delete[] arr;
}
