# README

# OPTION 2 (ADVANCED): Music Player

## What do it do? 

The **Music Player** has one big library that was given to us inside the `..\..\Structure\list_songs.txt`. We were given a task to make a music player with one wish list and one main list. where the list was using FIFO (first in first out) principles and where wish list was prioritised. We also had a mission to make a stack that worked as history of what songs was played with LIFO (last in first out) principles. We also made a UX with a menue to use the **Music Player**.   

# THE FILES

## app.cpp
**RESPONSIBILITY:** 
- User interface (music player menu)
- Reads keys and print songs.
- ALL `cout` and `cin` is here (only writing and printint **SOC**).

**CHOICES:** 
- use a `if` / `else if` checks, to check input from user. 
- has an own functions for printing out song information to folow **DRY** principles. 

## TSong.h
**RESPONSIBILITY:** 
- Defines what information a song contains. 

**CHOICES:** 
- `struct` since it only holds data. 


## TSongNode.h 
**RESPONSIBILITY:** 
- Holds a pointer to one song and pointers to the next and previous node

**Builds on:**
- Task 2 :  `TMovieNode` (but without deleting the song in a destructor)

**CHOICES:** 
-  No destructor since the nodes does not own the songs, the Master library does. 
- The same node is used by the list, queues and stack (**DRY**). 

## TSongList.h
**RESPONSIBILITY:** 
- Master library (where all the songs are stored)
    - The owner of the songs

**Builds on:**
- Task 2: `TMovieList` 

**CHOICES:** 
- A dummy node to avoid checking if list is empty every time a song is entered. 
- destructure removes songs and nodes, since it is the master library.

## TSongQueue.h
**RESPONSIBILITY:** 
- The wish- and main queue with FIFO principles.
    - Enqueue, always adds new nodes to the back of the queue. 
    - Dequeue, always removes nodes from the front. So the items that have been there longest go out first. 

**Builds on:**
-  Task 2: `TMovieList`
    - without deleting content, only nodes. 
    - just the back bone
- Task 4: `TQueue`
    - with nodes instead of fixed size arrays
    - has enqueue and dequeue logic. 

**CHOICES:** 
- removes only the node not the song. 
- own class that does not build on the `TSongList`. (as asked for in the assignment)

## TSongStack.h
**RESPONSIBILITY:** 
- Listening history that follows LIFO (Last In First Out) principles. 
    - Push puts the last played song on top, Pop takes the top song. 

**Builds on:**
- Task 4: `TStack`
    - only with pointers and not fixed size arrays. 
- Task 5: `TLinkedList`
    - linked list with no dummy node. 
- Task 2: `SearchFor`
    - typedef function and callback for `SeeHistory`


**CHOICES:**
- Dummy node is not needed since Push whould always work even if the stack is empty. 
- Pop and destructor do not remove songs only nodes. 
- `SeeHistory` to walk through the nodes without changing them. as well as not printing anything (**SOC**)


## TMusicPlayer.h
**RESPONSIBILITY:**
- Where all the files are connected together
- defining the master library, mainqueue and wishqueue

**Builds on:**
 - The template in `StructureReader.h`

**CHOICES:**
- `AddSongToQueue` to avoid repeating code (**DRY**)
- Implementing wrap around when we reach the last song in the list. 
- used `TSongNode` for selected to get **O(1)** instead of **O(n)** when goint to the next song. Since `TSong` do not know where the song is in the list. 


# MEMORY
- `TSongList` owns all the songs as a master library. 
- The queues and stacks only holds pointers to this list, they do not own any of the content.  


