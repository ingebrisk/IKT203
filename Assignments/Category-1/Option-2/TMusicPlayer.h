#pragma once

class TMusicPlayer{
private:
    TSongList library;

    bool songLibrary(const int aIndex, const int aTotalCount,const std::string& aArtist, const std::string& aTitle, const std::string& aYear, const std::string& aGenre, const std::string& aSource)
    {
        TSong* song = new TSong{aIndex, aArtist, aTitle, aYear, aGenre, aSource};
        library.Append(song);
        return true;
    }

    TSongNode* selected; 
    
    

public:

    
    void LoadSongs() {
        ReadSongsFromFile(this, &TMusicPlayer::songLibrary);
        selected = library.GetFirst();
    }

    int SongListSize(){
        return library.GetSize(); 
    }

    void SelectNext(){
        if (selected == nullptr) return;            // if empthy music list stop here

        if(selected->GetNext() != nullptr){         // if next is not empthy go to next
            selected = selected->GetNext();
        }else{
            selected = library.GetFirst();          // if next is empthy go to the first node 
        }
    }

    void SelectPrev(){
        if (selected == nullptr) return; 

        if(selected ==  library.GetFirst()){        // if selected is the first song in the library go to the back
            selected = library.GetLast();
        }else{
            selected = selected->GetPrev();
        }
    }

    TSong* GetSelectedSong(){
        if(selected==nullptr) return nullptr;
        return selected->GetSong();
    }

};

