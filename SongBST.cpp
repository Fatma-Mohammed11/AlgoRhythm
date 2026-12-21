#include "Song.h"
#include <iostream>
#include <string>
using namespace std;

// Node خاصة بالشجرة: بتشيل الأغنية + pointers الشمال واليمين
struct BSTNode {
    Song data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Song& s) : data(s), left(nullptr), right(nullptr) {}
};

class SongBST {
private:
    BSTNode* root;

public:
    SongBST() {
        root = nullptr;
    }

    void insert(int songId, string songName, string artistName, int songDuration) {
        Song newSong(songId, songName, artistName, songDuration);

        if (root == nullptr) {
            root = new BSTNode(newSong);
            cout << "Song added successfully\n";
            return;
        }

        BSTNode* current = root;
        while (true) {
            if (current->data.songId == songId) {
                cout << "Duplicate ID\n";
                return;
            }
            else if (current->data.songId > songId) {
                if (current->left == nullptr) {
                    current->left = new BSTNode(newSong);
                    cout << "Song added successfully\n";
                    return;
                }
                current = current->left;
            }
            else {
                if (current->right == nullptr) {
                    current->right = new BSTNode(newSong);
                    cout << "Song added successfully\n";
                    return;
                }
                current = current->right;
            }
        }
    }
    void inorder(BSTNode*current) {
            if (current == nullptr) {return;}
            inorder(current->left);
            cout<<current->data.songId<<" "<<current->data.songName<<" "<<current->data.artistName<<" " <<current->data.songDuration<<endl;
            inorder(current->right);
        }
    void display() {
        BSTNode* current = root;
        if (current == nullptr) {cout<<"No songs yet\n";return;}
        inorder(current);
    }
    bool searchHelper(BSTNode* current, string songname) {
        if (current == nullptr)
            return false;

        if (searchHelper(current->left, songname))
            return true;


        if (current->data.songName == songname)
            return true;


        if (searchHelper(current->right, songname))
            return true;

        return false;
    }

    void search(string songname) {
        if (searchHelper(root, songname)) {
            cout << "Song Found!" << endl;
        }
        else {
            cout << "Song Not Found!" << endl;
        }
    }

};