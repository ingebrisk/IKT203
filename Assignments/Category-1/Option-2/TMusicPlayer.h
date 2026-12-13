#pragma once
#include "StructureReader.h"
#include "TSongList.h"
#include "TSongQueue.h"
#include "TSongStack.h"
#include "TSong.h"

class TMusicPlayer{
private:
    // Master Library 
    TSongList library;

    // Time: O(1), Space: O(1)
    bool songLibrary(const int aIndex, const int aTotalCount,const std::string& aArtist, const std::string& aTitle, const std::string& aYear, const std::string& aGenre, const std::string& aSource)
    {
        TSong* song = new TSong{aIndex, aArtist, aTitle, aYear, aGenre, aSource};
        library.Append(song);
        return true;
    }

    TSongNode* selected = nullptr ; 
    
    TSongQueue mainQueue;

    TSongQueue wishQueue;

    // private function to reuse for different queues that uses FIFO, to folow DRY principles. 
    // Time: O(1) - fixed amount of assignments
    // Space: O(1)
    void AddSongToQueue(TSongQueue& queue){
        TSong* selectedSong = GetSelectedSong();
        if(selectedSong == nullptr) return; 
        queue.Enqueue(selectedSong);
    }

    TSongStack history; 

    // Songs that were playing when the user pressed "Play Previous".
    // Without this stack the current song would be overwritten and lost.
    TSongStack forward;

    TSong* nowPlaying = nullptr; 
     
public:

    // Time: O(n) - since it uses SongLibrary (O(1)) which is called once per song (n): n * O(1) = O(n)
    // Space: O(n)
    void LoadSongs() {
        ReadSongsFromFile(this, &TMusicPlayer::songLibrary);
        selected = library.GetFirst();
    }

    // Time: O(1), Space: O(1)
    int SongListSize(){
        return library.GetSize(); 
    }

    // Time: O(1), Space: O(1)
    void SelectNext(){
        if (selected == nullptr) return;            // if empthy music list stop here

        if(selected->GetNext() != nullptr){         // if next is not empthy go to next
            selected = selected->GetNext();
        }else{
            selected = library.GetFirst();          // if next is empthy go to the first node 
        }
    }

    // Time: O(1), Space: O(1)
    void SelectPrev(){
        if (selected == nullptr) return; 

        if(selected ==  library.GetFirst()){        // if selected is the first song in the library go to the back
            selected = library.GetLast();
        }else{
            selected = selected->GetPrev();
        }
    }

    // Time: O(1), Space: O(1)
    TSong* GetSelectedSong(){
        if(selected==nullptr) return nullptr;
        return selected->GetSong();
    }

    // Time: O(1), Space: O(1)
    void AddSongToWishQueue(){
        AddSongToQueue(wishQueue);
    }

    // Time: O(1), Space: O(1)
    void AddSongToMainQueue(){
        AddSongToQueue(mainQueue);
    }

    // Time: O(1), Space: O(1)
    void PlayNext(){
        // before new song playing put song in history
        if (nowPlaying != nullptr) { history.Push(nowPlaying); }
       
        // check if the queues is empty, if empty stop playing songs. 
        if(wishQueue.IsEmpty() && mainQueue.IsEmpty()){
            nowPlaying = nullptr; 
            return; 
        }
        
        if(!wishQueue.IsEmpty()){
            nowPlaying = wishQueue.Dequeue();   // if it is songs in wish queue play the first song 
        }else{
            nowPlaying = mainQueue.Dequeue();   // if wish is empthy, play next song from main queue
        }
        
    }

    // Time: O(1), Space: O(1)
    void PlayPrevious(){
        if(history.IsEmpty()) return;       // if history is empty, nothing happens

        // Keep the current song so it is not lost. It cannot go on the history stack, because then Pop() would just return the same song again.
        if(nowPlaying != nullptr) { forward.Push(nowPlaying); }

        nowPlaying = history.Pop();         // play the last played music (LIFO)
    }

    // Undo a "Play Previous". Go back to the song that was playing before.
    // Time: O(1), Space: O(1)
    void PlayForward(){
        if(forward.IsEmpty()) return;       // nothing to go forward to

        if(nowPlaying != nullptr) { history.Push(nowPlaying); }   // the current song is skipped -> history
        nowPlaying = forward.Pop();
    }

    // Time: O(1), Space: O(1)
    bool CanPlayForward(){
        return !forward.IsEmpty();
    }

    // Time: O(1), Space: O(1)
    TSong* GetNowPlaying(){
        return nowPlaying; 
    }  
    
    // Time: O(n) - calls SeeHistory and visits all the songs: n * O(1) = O(n)
    // Space: O(1)
    void ViewHistory(FRecentPlayed seeSongs){
        history.SeeHistory(seeSongs);
    }

    // Songs you can return to with "Play Forward" (next one on the top)
    // Time: O(n), Space: O(1)
    void ViewForward(FRecentPlayed seeSongs){
        forward.SeeHistory(seeSongs);
    }


    
};

