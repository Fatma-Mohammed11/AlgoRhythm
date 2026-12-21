#include "Song.h"
#include <iostream>
#include <string>
using namespace std;

// Node that stores song data and pointers to its left and right children.
struct BSTNode {
    Song data;
    BSTNode* left;
    BSTNode* right;

    // Initializes a new node with song data and null child pointers.
    BSTNode(const Song& s) : data(s), left(nullptr), right(nullptr) {}
};

class SongBST {
private:
    BSTNode* root;

    // Searches for a song by its ID using the BST properties.
    bool searchId(BSTNode* current, int songId) {
        if (current == nullptr)
            return false;

        if (current->data.songId == songId)
            return true;

        if (songId < current->data.songId)
            return searchId(current->left, songId);

        return searchId(current->right, songId);
    }

    // Removes a node recursively while maintaining the BST structure.
    BSTNode* removeHelper(BSTNode* current, int songId) {
        if (current == nullptr) {
            return nullptr;
        }

        if (songId < current->data.songId) {
            current->left = removeHelper(current->left, songId);
        }
        else if (songId > current->data.songId) {
            current->right = removeHelper(current->right, songId);
        }
        else {
            // Case 1: The node has no children.
            if (current->left == nullptr && current->right == nullptr) {
                delete current;
                return nullptr;
            }

            // Case 2: The node has only a right child.
            else if (current->left == nullptr) {
                BSTNode* temp = current->right;
                delete current;
                return temp;
            }

            // Case 2: The node has only a left child.
            else if (current->right == nullptr) {
                BSTNode* temp = current->left;
                delete current;
                return temp;
            }

            // Case 3: The node has two children.
            else {
                BSTNode* temp = current->right;

                // Finds the smallest node in the right subtree.
                while (temp->left != nullptr) {
                    temp = temp->left;
                }

                current->data = temp->data;

                current->right = removeHelper(current->right, temp->data.songId);
            }
        }

        return current;
    }

    // Deletes all nodes in the BST recursively to free allocated memory.
    void destroyTree(BSTNode* current) {
        if (current == nullptr) {
            return;
        }

        destroyTree(current->left);
        destroyTree(current->right);

        delete current;
    }

public:
    // Initializes an empty Binary Search Tree.
    SongBST() {
        root = nullptr;
    }

    // Inserts a new song into the BST based on its unique song ID.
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

    // Traverses the BST in inorder and displays songs in ascending order of IDs.
    void inorder(BSTNode* current) {
        if (current == nullptr) {
            return;
        }

        inorder(current->left);

        cout << current->data.songId << " "
             << current->data.songName << " "
             << current->data.artistName << " "
             << current->data.songDuration << endl;

        inorder(current->right);
    }

    // Checks if the BST is empty, then displays all stored songs.
    void display() {
        BSTNode* current = root;

        if (current == nullptr) {
            cout << "No songs yet\n";
            return;
        }

        inorder(current);
    }

    // Searches for a song by its name using recursive inorder traversal.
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

    // Displays whether a song with the given name exists in the BST.
    void search(string songname) {
        if (searchHelper(root, songname)) {
            cout << "Song Found!" << endl;
        }
        else {
            cout << "Song Not Found!" << endl;
        }
    }

    // Removes a song with the given ID from the BST.
    void remove(int songId) {
        if (root == nullptr) {
            cout << "No songs to remove\n";
            return;
        }

        if (searchId(root, songId) == false) {
            cout << "Song Not Found!\n";
            return;
        }

        root = removeHelper(root, songId);
        cout << "Song removed successfully\n";
    }

    // Calls destroyTree to free all allocated nodes when the object is destroyed.
    ~SongBST() {
        destroyTree(root);
        root = nullptr;
    }
};
