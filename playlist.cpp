#include "Playlist.h"
#include <iostream>
#include <cstdlib>     // rand, srand
#include <ctime>       // time

// Returns the node with this ID, or nullptr if it does not exist.
nodeptr playlist::findNode(int id) const {
    if (head == nullptr) return nullptr;
    nodeptr p = head;
    do {
        if (p->song.songId == id) return p;
        p = p->next;
    } while (p != head);
    return nullptr;
}

// Creates an empty playlist.
playlist::playlist() {
    head = nullptr;
    current = nullptr;
}

// Frees every node.
playlist::~playlist() {
    while (head != nullptr) {
        removeSong(head->song.songId);
    }
}

// Adds a song at the end. Returns false if the ID already exists.
bool playlist::addsong(Song song) {
    if (findNode(song.songId) != nullptr) return false;

    nodeptr newsong = new Dnode(song);

    if (head == nullptr) {                  // empty list
        head = newsong;
        current = newsong;
        newsong->next = newsong;
        newsong->prev = newsong;
    }
    else {                                  // put it between tail and head
        nodeptr tail = head->prev;
        newsong->prev = tail;
        newsong->next = head;
        tail->next = newsong;
        head->prev = newsong;
    }
    return true;
}

// Removes the song with this ID. Returns false if not found.
bool playlist::removeSong(int id) {
    nodeptr target = findNode(id);
    if (target == nullptr) return false;

    if (target->next == target) {           // only one song
        head = nullptr;
        current = nullptr;
    }
    else {
        target->prev->next = target->next;  // neighbours skip the target
        target->next->prev = target->prev;
        if (target == head) head = target->next;
        if (target == current) current = target->next;
    }
    delete target;
    return true;
}

// Makes the song with this ID the current one. False if not found.
bool playlist::playSong(int id) {
    nodeptr target = findNode(id);
    if (target == nullptr) return false;
    current = target;
    return true;
}

// Moves to the next song (wraps from last to first) and prints it.
void playlist::next() {
    if (head == nullptr) {
        std::cout << "Playlist is empty" << std::endl;
        return;
    }
    current = current->next;
    std::cout << "Now playing: " << current->song.songName << std::endl;
}

// Moves to the previous song (wraps from first to last) and prints it.
void playlist::previous() {
    if (head == nullptr) {
        std::cout << "Playlist is empty" << std::endl;
        return;
    }
    current = current->prev;
    std::cout << "Now playing: " << current->song.songName << std::endl;
}

// Prints all songs in playlist order.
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
        std::cout << counter << ". " << p->song.songName
                  << " - " << p->song.artistName
                  << " (" << sec / 60 << ":"
                  << (sec % 60 < 10 ? "0" : "") << sec % 60 << ")"
                  << " [ID " << p->song.songId << "]" << std::endl;
        p = p->next;
    } while (p != head);
}

// Copies the playing song into s. False if the playlist is empty.
bool playlist::getCurrent(Song& s) const {
    if (current == nullptr) return false;
    s = current->song;
    return true;
}

// Number of songs in the playlist.
int playlist::getCount() const {
    if (head == nullptr) return 0;
    int count = 0;
    nodeptr p = head;
    do {
        count++;
        p = p->next;
    } while (p != head);
    return count;
}

// Copies the song at a position (0 = first) into out. False if out of range.
bool playlist::getSongAt(int index, Song& out) const {
    if (head == nullptr || index < 0) return false;
    nodeptr p = head;
    for (int i = 0; i < index; i++) {
        p = p->next;
        if (p == head) return false;        // index too big
    }
    out = p->song;
    return true;
}

// True if there are no songs.
bool playlist::isEmpty() const {
    return head == nullptr;
}

// Randomly reorders the songs.
// The song that is playing stays the same.
void playlist::shuffle() {
    int count = getCount();
    if (count < 2) return;

    static bool seeded = false;             // seed the random numbers once
    if (!seeded) {
        srand(time(0));
        seeded = true;
    }

    // store every node pointer in an array
    nodeptr* arr = new nodeptr[count];
    nodeptr p = head;
    for (int i = 0; i < count; i++) {
        arr[i] = p;
        p = p->next;
    }

    // shuffle the array: swap each position with a random earlier one
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        nodeptr temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // relink the nodes in the new order (still a circle)
    for (int i = 0; i < count; i++) {
        arr[i]->next = arr[(i + 1) % count];
        arr[i]->prev = arr[(i - 1 + count) % count];
    }
    head = arr[0];

    delete[] arr;                           // free the temporary array
}
