// Option 2 part of Assignments/Category-1

#include <iostream> 
#include "app.h"
#include "TSong.h"
#include "TMusicPlayer.h"

using namespace std;

// Time: O(1), Space: O(1)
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
        TSong* playing = musicPlayer.GetNowPlaying();

        cout << "--------------------------------------------------------" << endl; 
        cout << "SONG PLAYING:    ";
        if (playing == nullptr){
            cout << "   No song playing   " << endl;
        }else{
            printSong(playing);
        }
        cout << "SELECTED: ";
        printSong(song);
        cout << "------------------------ menue --------------------------" << endl;

        cout << "[a] browse left, [d] browse right, [q] quit" << endl;
        cout << "[w] add SELECTED to wish queue, [m] add SELECTED to main queue" << endl;
        cout << "[n] play next, [p] play previous song, [h] see history" << endl; 
        
        
        
        string scroll;
        cin >> scroll; 


        if(scroll == "a"){
            musicPlayer.SelectPrev();
        }else if (scroll == "d"){
            musicPlayer.SelectNext();
        }else if (scroll == "q"){
            break; 
        }else if (scroll == "w"){
            musicPlayer.AddSongToWishQueue();
            cout << "Is added to wish queue" << endl; 
        }else if (scroll == "m"){
            musicPlayer.AddSongToMainQueue();
            cout << "Is added to main queue" << endl;
        }else if (scroll == "p"){
            musicPlayer.PlayPrevious(); 
        }else if (scroll == "n"){
            musicPlayer.PlayNext();
        }else if(scroll == "h") {
            cout << "---------- HISTORY --------- (last song played on the top)" << endl; 
            musicPlayer.ViewHistory(printSong);
        }
        else{
            cout << "Non valid input " << endl;
        }
        
    
        
    }
    cout << "Goodbye" << endl;

    return 0;
}