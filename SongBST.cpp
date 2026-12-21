#include "SongBST.h"

// Constructor
SongBST::SongBST() {
    root = nullptr;
}

// Insert
void SongBST::insert(int songId, string songName, string artistName, int songDuration) {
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

// Search
void SongBST::search(string songname) {
    if (searchHelper(root, songname)) {
        cout << "Song Found!" << endl;
    }
    else {
        cout << "Song Not Found!" << endl;
    }
}

// Inorder
void SongBST::inorder(BSTNode* current) {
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

// Display
void SongBST::display() {
    BSTNode* current = root;

    if (current == nullptr) {
        cout << "No songs yet\n";
        return;
    }

    inorder(current);
}

// Remove by song name
void SongBST::remove(string songName) {
    if (root == nullptr) {
        cout << "No songs to remove\n";
        return;
    }

    int songId = findSongId(root, songName);

    if (songId == -1) {
        cout << "Song Not Found!\n";
        return;
    }

    root = removeHelper(root, songId);
    cout << "Song removed successfully\n";
}

// Destructor
SongBST::~SongBST() {
    destroyTree(root);
    root = nullptr;
}

// ==================== Private Function Definitions ====================

// Search ID
bool SongBST::searchId(BSTNode* current, int songId) {
    if (current == nullptr)
        return false;

    if (current->data.songId == songId)
        return true;

    if (songId < current->data.songId)
        return searchId(current->left, songId);

    return searchId(current->right, songId);
}

// Find song ID using song name
int SongBST::findSongId(BSTNode* current, string songName) {
    if (current == nullptr)
        return -1;

    if (current->data.songName == songName)
        return current->data.songId;

    int result = findSongId(current->left, songName);

    if (result != -1)
        return result;

    return findSongId(current->right, songName);
}

// Search helper
bool SongBST::searchHelper(BSTNode* current, string songname) {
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

// Remove helper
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

// Destroy tree
void SongBST::destroyTree(BSTNode* current) {
    if (current == nullptr) {
        return;
    }

    destroyTree(current->left);
    destroyTree(current->right);

    delete current;
}
