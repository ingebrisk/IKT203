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

    // O(1)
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
    // O(1) - fixed amount of assignments
    void AddSongToQueue(TSongQueue& queue){
        TSong* selectedSong = GetSelectedSong();
        if(selectedSong == nullptr) return; 
        queue.Enqueue(selectedSong);
    }

    TSongStack history; 

    TSong* nowPlaying = nullptr; 
     
public:

    // O(n) - since it uses SongLibrary (O(1)) which is called once per song (n): n * O(1) = O(n)
    void LoadSongs() {
        ReadSongsFromFile(this, &TMusicPlayer::songLibrary);
        selected = library.GetFirst();
    }

    //O(1)
    int SongListSize(){
        return library.GetSize(); 
    }

    //O(1)
    void SelectNext(){
        if (selected == nullptr) return;            // if empthy music list stop here

        if(selected->GetNext() != nullptr){         // if next is not empthy go to next
            selected = selected->GetNext();
        }else{
            selected = library.GetFirst();          // if next is empthy go to the first node 
        }
    }

    //O(1)
    void SelectPrev(){
        if (selected == nullptr) return; 

        if(selected ==  library.GetFirst()){        // if selected is the first song in the library go to the back
            selected = library.GetLast();
        }else{
            selected = selected->GetPrev();
        }
    }

    // O(1)
    TSong* GetSelectedSong(){
        if(selected==nullptr) return nullptr;
        return selected->GetSong();
    }

    // O(1)
    void AddSongToWishQueue(){
        AddSongToQueue(wishQueue);
    }

    // O(1)
    void AddSongToMainQueue(){
        AddSongToQueue(mainQueue);
    }

    // O(1)
    void PlayNext(){
        // before new song playing put song in history
        if (nowPlaying != nullptr) { history.Push(nowPlaying); }
       
        // check if the queues is empty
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

    // O(1)
    void PlayPrevious(){
        if(history.IsEmpty()) return;
        else{
            nowPlaying = history.Pop();
        }
    }

    // O(1)
    TSong* GetNowPlaying(){
        return nowPlaying; 
    }  
    
    // O(n) calls SeeHistory and visits all the songs: n * O(1) = O(n)
    void ViewHistory(FRecentPlayed seeSongs){
        history.SeeHistory(seeSongs);
    }


    
};

