# Playlist Management

## Overview

This part manages the playlist of the music player. The songs are stored in a
**circular doubly linked list**: every song knows the song after it and the song
before it, and the last song connects back to the first. Because of this, moving
forward from the last song goes to the first one, and moving backward from the
first song goes to the last one, so the playlist never "runs out".

The playlist always remembers two things: where it **starts** (the first song)
and which song is **playing now**.

## What a song contains

Each song has an ID (unique), a title, an artist and a duration in seconds.

## Functions

**addsong**: Adds a song to the end of the playlist. If a song with the same ID
already exists, it is not added. It returns whether the song was added, so the
menu can show a message. If the playlist was empty, the new song becomes the
current song.

**removeSong**: Deletes the song with the given ID. It returns whether the song
was found. If the deleted song was the one playing, the next song becomes the
current one. If it was the only song, the playlist becomes empty.

**playSong**: Makes the song with the given ID the current song. It returns
whether the song was found. It only changes the current song and prints nothing.

**next**: Moves to the next song and prints its title. After the last song it
wraps around to the first.

**previous**: Moves to the previous song and prints its title. Before the first
song it wraps around to the last.

**shuffle**: Randomly changes the order of the songs. No songs are lost or
duplicated, and the song that is playing stays the same.

**display**: Prints all the songs in order, with their title, artist and
duration.

**getCurrent**: Gives the song that is playing now. It returns false if the
playlist is empty, so check the result before using the song. Useful for the
playback history.

**getSongs**: Returns a copy of all the songs in playlist order. Useful for
saving the playlist to a file. Changing the copy does not affect the playlist.

**isEmpty**: Tells whether the playlist has no songs.

## Notes for the team

- `addsong`, `removeSong` and `playSong` do not print messages. The menu should
  check what they return and print the message.
- If you want to save the song that was playing to the history, call
  `getCurrent` before calling `next` or `previous`.
- If a song is deleted from the search tree, also call `removeSong` here, so the
  two stay in sync.
- Pass the playlist to functions by reference. Copying a playlist is not allowed.
- The file contains no `main`, so it can be included in the main program.
