# 🌳 Fatma's Contribution

### Binary Search Tree: Song Storage & Search

**Project:** AlgoRhythm – C++ Music Player

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![Build](https://img.shields.io/badge/build-CMake-green?logo=cmake)

---

## 01. My Role

My responsibility in AlgoRhythm is the **Binary Search Tree (`SongBST`)**, the component that stores every song ordered by its unique ID and lets the user search for songs by name.

The tree works next to the playlist: the playlist handles playback and navigation, while the BST handles lookup.

---

## 02. Data Structure Design

### Node (`BSTNode`)

Each node holds a full `Song` object and two child pointers.

```
          BSTNode
   ┌─────────────────┐
   │ Song data       │  ← id, name, artist, duration
   │ BSTNode* left   │  ← IDs smaller than this node
   │ BSTNode* right  │  ← IDs larger than this node
   └─────────────────┘
```

### Ordering rule

The tree is ordered by **`songId`**:

- smaller ID → left subtree
- larger ID → right subtree
- duplicate IDs are not allowed

Example after inserting IDs `50, 30, 70, 20, 40`:

```
        50
       /  \
     30    70
    /  \
  20    40
```

An inorder traversal visits the IDs in ascending order: `20, 30, 40, 50, 70`.

---

## 03. Implemented Operations

| Operation | Description |
|---|---|
| `insert()` | Adds a song at the correct position using an iterative walk down the tree. Rejects a duplicate ID |
| `searchId()` | Checks whether an ID exists, using the BST property to go left or right (recursive) |
| `search()` | Looks up a song by **name** and prints its ID, name, artist, and duration |
| `display()` / `inorder()` | Prints all songs sorted by ID using inorder traversal |
| `remove()` | Removes a song by name |
| `removeById()` | Removes a song by ID, with no extra output |
| `removeHelper()` | Recursive deletion that keeps the BST valid |
| `destroyTree()` | Frees all nodes in postorder |

### Deleting a node: the three cases

`removeHelper()` handles every case while keeping the BST structure valid:

| Case | Situation | What happens |
|---|---|---|
| **1** | Node has no children | The node is deleted and the parent link becomes `nullptr` |
| **2** | Node has one child | The child takes the node's place |
| **3** | Node has two children | The node takes the data of its **inorder successor** (smallest node in the right subtree), then that successor is deleted |

### Searching by name

The tree is ordered by ID, not by name, so a search by name checks the nodes one by one (a full traversal), stopping as soon as a match is found.

---

## 04. Complexity

| Operation | Time | Note |
|---|---|---|
| Insert | O(h) | h = height of the tree |
| Search by ID | O(h) | Uses the BST property |
| Search by name | O(n) | Tree is ordered by ID, so every node may be visited |
| Remove by ID | O(h) | |
| Remove by name | O(n) | Name lookup first, then removal by ID |
| Display (inorder) | O(n) | |

For a balanced tree `h = log n`. In the worst case (IDs inserted in sorted order) `h = n`.

---

## 05. Memory Safety

- The destructor calls `destroyTree()`, which frees every node, so there are no memory leaks.
- Copying is disabled (`= delete`) for the copy constructor and the assignment operator, which prevents double-delete bugs.

---

## 06. Role Inside the Application

| Menu option | How it uses the BST |
|---|---|
| **2. Add New Song** | Every song added to the playlist is also inserted into the tree |
| **3. Remove Song** | The song is removed from the tree with `removeById()` |
| **7. Search for a Song** | Calls `search()` to find a song by its name |
| Startup | Songs loaded from `songs.txt` are inserted into the tree |

`removeById()` was added during integration so the main program can delete by ID and report the complete result itself.

---

## 07. Files

| File | Description |
|---|---|
| `SongBST.h` | Node struct and class declaration |
| `SongBST.cpp` | Implementation of all tree operations |

---

## 08. How to Build and Run

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Run the program from the folder that contains `songs.txt`:

```bash
./AlgoRhythm        # Linux / macOS
AlgoRhythm.exe      # Windows
```

---

*A tree built for fast lookups, and deletion that never breaks the structure.*
