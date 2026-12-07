#pragma onces
#include "TSong.h"

class TSongNode{
private: 
    TSong* song; 
    TSongNode* next;
    TSongNode* prev; 
public: 
    TSongNode(TSong* s){
        song = s; 
        next = nullptr; 
        prev = nullptr;
    }

    TSong* GetSong(){return song;}

    TSongNode* GetNext(){return next;}

    TSongNode* GetPrev(){return prev;}

    void SetNext(TSongNode* n){
        next = n;
    }

    void SetPrev(TSongNode* p){
        prev = p;
    }
};

