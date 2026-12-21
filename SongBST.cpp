
// Song Binary Search Tree Implementation
// Original work: Fatma
// Integrated and modified by: Mariam

#include "SongBST.h"

SongBST::SongBST() {
    root = nullptr;
}

void SongBST::insert(int songId, string songName,
                     string artistName, int songDuration) {

    if (searchId(root, songId)) {
        cout << "Song ID already exists!\n";
        return;
    }

    Song newSong(songId, songName, artistName, songDuration);
    BSTNode* newNode = new BSTNode(newSong);

    if (root == nullptr) {
        root = newNode;
        return;
    }

    BSTNode* current = root;
    BSTNode* parent = nullptr;

    while (current != nullptr) {
        parent = current;

        if (songId < current->data.songId) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    if (songId < parent->data.songId) {
        parent->left = newNode;
    }
    else {
        parent->right = newNode;
    }
}

bool SongBST::searchId(BSTNode* current, int songId) {
    if (current == nullptr) {
        return false;
    }

    if (current->data.songId == songId) {
        return true;
    }

    if (songId < current->data.songId) {
        return searchId(current->left, songId);
    }

    return searchId(current->right, songId);
}

bool SongBST::searchHelper(BSTNode* current, string songName) {
    if (current == nullptr) {
        return false;
    }

    if (current->data.songName == songName) {
        cout << "Song found!\n";
        cout << "ID: " << current->data.songId << endl;
        cout << "Name: " << current->data.songName << endl;
        cout << "Artist: " << current->data.artistName << endl;
        cout << "Duration: " << current->data.songDuration
             << " seconds\n";

        return true;
    }

    if (searchHelper(current->left, songName)) {
        return true;
    }

    return searchHelper(current->right, songName);
}

void SongBST::search(string songName) {
    if (!searchHelper(root, songName)) {
        cout << "Song Not Found!\n";
    }
}

void SongBST::inorder(BSTNode* current) {
    if (current == nullptr) {
        return;
    }

    inorder(current->left);

    cout << current->data.songId << " - "
         << current->data.songName << " - "
         << current->data.artistName << " - "
         << current->data.songDuration << " sec\n";

    inorder(current->right);
}

void SongBST::display() {
    if (root == nullptr) {
        cout << "No songs in the tree\n";
        return;
    }

    cout << "\nSongs sorted by ID:\n";
    inorder(root);
}

int SongBST::findSongId(BSTNode* current, string songName) {
    if (current == nullptr) {
        return -1;
    }

    if (current->data.songName == songName) {
        return current->data.songId;
    }

    int leftResult = findSongId(current->left, songName);

    if (leftResult != -1) {
        return leftResult;
    }

    return findSongId(current->right, songName);
}

BSTNode* SongBST::removeHelper(BSTNode* current, int songId) {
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
        // Case 1: No children
        if (current->left == nullptr &&
            current->right == nullptr) {

            delete current;
            return nullptr;
        }

        // Case 2: One child
        if (current->left == nullptr) {
            BSTNode* temp = current->right;
            delete current;
            return temp;
        }

        if (current->right == nullptr) {
            BSTNode* temp = current->left;
            delete current;
            return temp;
        }

        // Case 3: Two children
        BSTNode* successor = current->right;

        while (successor->left != nullptr) {
            successor = successor->left;
        }

        current->data = successor->data;

        current->right = removeHelper(
            current->right,
            successor->data.songId
        );
    }

    return current;
}

void SongBST::remove(string songName) {
    int id = findSongId(root, songName);

    if (id == -1) {
        cout << "Song Not Found!\n";
        return;
    }

    root = removeHelper(root, id);
    cout << "Song removed successfully\n";
}

// Removes by ID without printing a success message.
// main.cpp is responsible for reporting the complete operation.
void SongBST::removeById(int songId) {
    if (root == nullptr || !searchId(root, songId)) {
        return;
    }

    root = removeHelper(root, songId);
}

void SongBST::destroyTree(BSTNode* current) {
    if (current == nullptr) {
        return;
    }

    destroyTree(current->left);
    destroyTree(current->right);

    delete current;
}

SongBST::~SongBST() {
    destroyTree(root);
}
