# 🎧 AlgoRhythm

**A console-based music player in C++, built entirely on custom-made data structures.**

AlgoRhythm manages a playlist, tracks playback history, supports undo, and saves your library between sessions. No `std::vector`, `std::stack`, or `std::list` is used. Every structure is implemented from scratch.

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![Build](https://img.shields.io/badge/build-CMake-green?logo=cmake)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

---

## ✨ Features

- 📋 **Playlist management**: add, remove, and view songs
- ⏭️ **Navigation**: next song (circular, wraps from last to first) and previous song
- 🔀 **Shuffle**: Fisher-Yates algorithm
- 🔍 **Search** songs by name
- 🎯 **Play by ID**: jump straight to any song
- 🕘 **Playback history** with **Previous** and **Undo**
- 💾 **Persistence**: the library is saved to `songs.txt` and loaded on startup
- 🛡️ **Input validation** and protection against invalid operations (e.g. removing the song that is currently playing)

---

## 🧱 Data Structures

| Structure | Files | Role in the app |
|---|---|---|
| **Circular Doubly Linked List** | `Playlist.h`, `playlist.cpp` | Stores the playlist and handles navigation and shuffle |
| **Binary Search Tree** | `SongBST.h`, `SongBST.cpp` | Stores songs ordered by ID and supports lookup by name |
| **Stack** (linked-list based) | `PlaybackHistory.h`, `stack.cpp` | Powers playback history and undo |

### Complexity

| Operation | Structure | Time |
|---|---|---|
| Add song (with duplicate check) | Circular linked list | O(n) |
| Remove song | Circular linked list | O(n) |
| Next song | Circular linked list | O(1) |
| Shuffle | Array + relink | O(n) |
| Insert by ID | BST | O(h) |
| Search by name | BST (full traversal) | O(n) |
| Push / Pop | Stack | O(1) |
| Remove all occurrences of an ID | Stack | O(n) |

*h is the height of the tree. The BST is ordered by ID, so searching by name has to traverse the whole tree.*

---

## 🚀 Getting Started

### Requirements

- A C++17 compiler (GCC, Clang, or MSVC)
- CMake 3.15 or newer

### Build and run

```bash
git clone <repository-url>
cd <repository-folder>

mkdir build
cd build
cmake ..
cmake --build .
```

Run the executable from the folder that contains `songs.txt`, because the program reads and writes it in the working directory.

```bash
./AlgoRhythm        # Linux / macOS
AlgoRhythm.exe      # Windows
```

---

## 🎮 Usage

```
========== AlgoRhythm ==========
1. View Playlist
2. Add New Song
3. Remove Song
4. Play Next Song
5. Play Previous Song
6. Playback History
7. Search for a Song
8. Play Song by ID
9. Shuffle Playlist
10. Undo
11. Exit
```

| Option | What it does |
|---|---|
| **1** | Lists all songs as `1. Name - Artist (3:45) [ID 5]` |
| **2** | Adds a song (ID, name, artist, duration in seconds). Rejects duplicate IDs and invalid values |
| **3** | Removes a song by ID from the playlist, the tree, and the history. The currently playing song cannot be removed |
| **4** | Plays the next song and records it in the history |
| **5** | Goes back to the previously played song using the history |
| **6** | Shows the current song and the playback history (most recent first) |
| **7** | Searches by exact song name (case-sensitive) and prints the song's details |
| **8** | Plays a specific song by its ID |
| **9** | Shuffles the playlist order |
| **10** | Undoes the last "Previous" action |
| **11** | Saves and exits |

### How History and Undo work

Two stacks work together: `historyStack` holds songs played before, and `undoStack` holds songs you stepped back from.

```
Play 1 → 2 → 3      history: [2, 1]   current: 3
Previous            history: [1]      current: 2   undo: [3]
Undo                history: [2, 1]   current: 3
Play a new song     undo stack is cleared
```

---

## 💾 Data File Format

Songs are stored one per line in `songs.txt`:

```
<id> "<name>" "<artist>" <duration_in_seconds>
```

Example:

```
1 "Shape of You" "Ed Sheeran" 233
2 "Blinding Lights" "The Weeknd" 200
```

Names are quoted, so spaces are supported. Lines with invalid data (non-positive ID or duration, empty name or artist) are skipped on load. The file is updated after every add or remove, and again on exit.

---

## 📁 Project Structure

```
AlgoRhythm/
├── main.cpp              # Menu loop and system integration
├── Song.h                # Song struct
├── Playlist.h            # Circular doubly linked list (declaration)
├── playlist.cpp          # Circular doubly linked list (implementation)
├── SongBST.h             # Binary search tree (declaration)
├── SongBST.cpp           # Binary search tree (implementation)
├── PlaybackHistory.h     # Stack and PlaybackHistory (declaration)
├── PlaybackHistory.cpp   # History and undo logic
├── stack.cpp             # Stack implementation
├── FileManager.h         # Save and load functions
├── InputHandler.h        # Menu input helper
├── songs.txt             # Saved song library
└── CMakeLists.txt
```

---

## 🧠 Design Notes

- **Two views of the same data.** Every song lives in both the playlist (for playback and display) and the BST (for search). `main.cpp` keeps them in sync on every add and remove.
- **Safe memory management.** Every structure has a destructor that frees its nodes, and copying is disabled (`= delete`) to prevent double-delete bugs.
- **Consistent removal.** Deleting a song also removes its ID from both history stacks, so history never points to a song that no longer exists.

---

## 👩‍💻 Team

| Member | Contribution |
|---|---|
| **Malak** | Stack and Playback History |
| **Fatma** | Binary Search Tree |
| **Mariam** | Main menu, system integration, file persistence, input validation |
| **_Name_** | Circular Doubly Linked List (Playlist) |

---

## 🔮 Future Improvements

- Case-insensitive and partial-match search
- Search by artist
- Sorting the playlist by name, artist, or duration
- Multiple playlists
- Faster search by name using a second tree or a hash table
