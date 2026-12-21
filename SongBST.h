#ifndef ALGORHYTHM_SONGBST_H
#define ALGORHYTHM_SONGBST_H
#ifndef BST_H
#define BST_H
#include "Song.h"
#include <iostream>
#include <string>
using namespace std;

struct BSTNode {
    Song data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Song& s) : data(s), left(nullptr), right(nullptr) {}
};

class SongBST {
private:
    BSTNode* root;
    bool searchId(BSTNode* current, int songId);
    int findSongId(BSTNode* current, string songName);
    BSTNode* removeHelper(BSTNode* current, int songId);
    void destroyTree(BSTNode* current);
    bool searchHelper(BSTNode* current, string songname);
    void inorder(BSTNode* current);

public:
    SongBST();
    void insert(int songId, string songName, string artistName, int songDuration);
    void search(string songname);
    void display();
    void remove(string songName);
    ~SongBST();
};

#endif
#endif //ALGORHYTHM_SONGBST_H
