#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

struct Song {
    int id;
    std::string title;
    std::string artist;
    int duration;       
};

struct Dnode {
    Song song;
    Dnode* next;
    Dnode* prev;

    Dnode(Song s) {
        song = s;
        next = nullptr;
        prev = nullptr;
    }
};
typedef Dnode* nodeptr;

class playlist {
private:
    Dnode* head;
    Dnode* current;

public:
    playlist() {
        head = nullptr;
        current = nullptr;
    }
    
    playlist(const playlist&) = delete;
    playlist& operator=(const playlist&) = delete;

    bool addsong(Song song) {
        if (head != nullptr) {
            nodeptr p = head;
            do {
                if (p->song.id == song.id) {
                    return false;              
                }
                p = p->next;
            } while (p != head);
        }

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

    void display() {
        if (head == nullptr) {
            std::cout << "No songs added yet" << std::endl;
            return;
        }
        nodeptr p = head;
        int counter = 0;
        do {
            counter++;
            std::cout << counter << ". " << p->song.title
                      << " - " << p->song.artist
                      << " (" << p->song.duration << " sec)" << std::endl;
            p = p->next;
        } while (p != head);
    }

    void next() {
        if (head == nullptr) {
            std::cout << "Playlist is empty" << std::endl;
            return;
        }
        current = current->next;
        std::cout << "Now playing: " << current->song.title << std::endl;
    }

    void previous() {
        if (head == nullptr) {
            std::cout << "Playlist is empty" << std::endl;
            return;
        }
        current = current->prev;
        std::cout << "Now playing: " << current->song.title << std::endl;
    }

    bool removeSong(int id) {
        if (head == nullptr) return false;

        nodeptr target = head;
        while (target->song.id != id) {
            target = target->next;
            if (target == head) return false;   
        }

        if (target->next == target) {          
            head = nullptr;
            current = nullptr;
        }
        else {
            target->prev->next = target->next;
            target->next->prev = target->prev;
            if (target == head) head = target->next;
            if (target == current) current = target->next;
        }

        delete target;
        return true;
    }

    bool getCurrent(Song& s) {
        if (current == nullptr) return false;
        s = current->song;
        return true;
    }

    std::vector<Song> getSongs() {
        std::vector<Song> songs;
        if (head == nullptr) return songs;

        nodeptr p = head;
        do {
            songs.push_back(p->song);
            p = p->next;
        } while (p != head);
        return songs;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    bool playSong(int id) {
        if (head == nullptr) return false;

        nodeptr p = head;
        do {
            if (p->song.id == id) {
                current = p;
                return true;
            }
            p = p->next;
        } while (p != head);
        return false;
    }

    void shuffle() {
        if (head == nullptr || head->next == head) return;  

        Song playing = current->song;                
        std::vector<Song> songs = getSongs();

        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(songs.begin(), songs.end(), gen);   

        while (head != nullptr) {                    
            removeSong(head->song.id);
        }
        for (Song s : songs) {                       
            addsong(s);
        }

        playSong(playing.id);                    
    }

    ~playlist() {
        while (head != nullptr) {
            removeSong(head->song.id);
        }
    }
};
