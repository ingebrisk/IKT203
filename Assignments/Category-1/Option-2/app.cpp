// Option 2 part of Assignments/Category-1

#include <iostream> 
#include "app.h"
#include "song.h"
#include "StructureReader.h"
#include "node.h"
#include "TSongList.h"
#include "TMusicPlayer.h"
using namespace std;


int RunApp(int argc, char* argv[]) {


    TMusicPlayer musicPlayer;

    musicPlayer.LoadSongs();
    cout << "Size of music player song list is: " << musicPlayer.SongListSize() << endl;

    // musicplayer menue


    return 0;
}