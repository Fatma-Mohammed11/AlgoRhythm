
#ifndef ALGORHYTHM_SONGBST_H
#define ALGORHYTHM_SONGBST_H

#include "Song.h"
#include <iostream>
#include <string>

using namespace std;

struct BSTNode {
    Song data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Song& s)
        : data(s), left(nullptr), right(nullptr) {
    }
};

class SongBST {
private:
    BSTNode* root;

    bool searchId(BSTNode* current, int songId);
    int findSongId(BSTNode* current, string songName);

    BSTNode* removeHelper(BSTNode* current, int songId);

    void destroyTree(BSTNode* current);

    bool searchHelper(BSTNode* current, string songName);
    void inorder(BSTNode* current);

public:
    SongBST();

    SongBST(const SongBST&) = delete;
    SongBST& operator=(const SongBST&) = delete;

    void insert(int songId, string songName,
                string artistName, int songDuration);

    void search(string songName);

    void display();

    void remove(string songName);

    void removeById(int songId);

    ~SongBST();
};

#endif
