# Category 1 – Option 2: Console Music Player

Option 2 is selected.

The program loads the 50 songs in `list_songs.txt` into a master library and opens a menu.

## Menu
| Key | What it does |
|---|---|
| `a` / `d` | Browses left / right in the library. Wraps around at the first and last song |
| `w` | Adds the selected song to the wish queue |
| `m` | Adds the selected song to the main queue |
| `n` | Plays the next song: the wish queue first, then the main queue. The song that was playing goes onto the history stack |
| `p` | Plays the previous song by popping the history stack |
| `h` | Shows the history, with the last song played on top |
| `q` | Quits |

When both queues are empty, `n` stops playback ("No song playing").

## Files
| File | Purpose |
|---|---|
| `app.cpp` | Console UI. All `cout` and `cin` are here (SoC) |
| `TMusicPlayer.h` | Connects the library, the two queues and the history. Loads songs with `ReadSongsFromFile` |
| `TSong.h` | `TSong` struct (ID, artist, title, year, genre, source) |
| `TSongNode.h` | Node with a song pointer and `next` / `prev` pointers |
| `TSongList.h` | Master library. Doubly linked list with a dummy node |
| `TSongQueue.h` | FIFO queue used for the wish queue and the main queue |
| `TSongStack.h` | LIFO stack used for the listening history, and the `FRecentPlayed` typedef |

The list builds on `TMovieList` from Submission 2, and the queue and stack build on `TQueue` and `TStack` from Submission 4.
They use linked nodes instead of fixed-size arrays.
