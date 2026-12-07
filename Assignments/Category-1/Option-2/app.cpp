// Option 2 part of Assignments/Category-1

#include <iostream> 
#include "app.h"
#include "song.h"
#include "StructureReader.h"
#include "node.h"
#include "TSongList.h"
#include "TSongQueue.h"
#include "TSongStack.h"
#include "TMusicPlayer.h"
using namespace std;

void printSong(TSong* song){
    if(song == nullptr){return;};
    cout << song->artist << " - " << song->title << endl;
}


int RunApp(int argc, char* argv[]) {


    TMusicPlayer musicPlayer;

    musicPlayer.LoadSongs();
    cout << "Size of music player song list is: " << musicPlayer.SongListSize() << endl;
    bool showSong = true; 
    // musicplayer menue
    while (true){
        TSong* song = musicPlayer.GetSelectedSong();

        // implementation for later 
        //cout << "Pick a song from 1 to "<< musicPlayer.SongListSize() << endl; 
        //string choice; 
        //cin >> choice; 
        //cout << "playing: Song " << choice << " - " ;

        
        if (showSong == true){
            printSong(song);
        }
        cout << "[a] prev, [d] next, [q] quit" << endl;
         
        
        string scroll;
        cin >> scroll; 


        if(scroll == "a"){
            musicPlayer.SelectPrev();
            showSong = true;
        }else if (scroll == "d"){
            musicPlayer.SelectNext();
            showSong = true; 
        }else if (scroll == "q"){
            break; 
        }else{
            cout << "Non valid input " << endl;
            showSong = false; 
        }
        
    
        
    }
    cout << "Goodbye" << endl;

    return 0;
}