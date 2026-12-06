// Option 2 part of Assignments/Category-1

#include <iostream> 
#include "app.h"
#include "song.h"
#include "StructureReader.h"
#include "node.h"
#include "TSongList.h"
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
 
    // musicplayer menue
    while (true){
        TSong* song = musicPlayer.GetSelectedSong();

        // implementation for later 
        //cout << "Pick a song from 1 to "<< musicPlayer.SongListSize() << endl; 
        //string choice; 
        //cin >> choice; 
        //cout << "playing: Song " << choice << " - " ;

        printSong(song);

        cout << "Scroll to the left (prev) with (a) and scroll to the right (next) with (d). q for quit" << endl;
        
        string scroll;
        cin >> scroll; 

        if(scroll == "a"){
            musicPlayer.SelectPrev();
        }else if (scroll == "d"){
            musicPlayer.SelectNext();
        }else if (scroll == "q"){
            break; 
        }else{
            cout << "Non valid input, still playing:  ";
        }


        
    
        
    }
    cout << "Goodbye" << endl;

    return 0;
}