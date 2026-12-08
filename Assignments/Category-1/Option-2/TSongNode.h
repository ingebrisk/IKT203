#pragma once
#include "TSong.h"

class TSongNode{
private: 
    TSong* song; 
    TSongNode* next;
    TSongNode* prev; 
public: 
    // O(1) - no loops, and fixed number of assignments
    TSongNode(TSong* s){
        song = s; 
        next = nullptr; 
        prev = nullptr;
    }

    // O(1)
    TSong* GetSong(){return song;}

    // O(1)
    TSongNode* GetNext(){return next;}

    // O(1)
    TSongNode* GetPrev(){return prev;}

    // O(1)
    void SetNext(TSongNode* n){
        next = n;
    }

    // O(1)
    void SetPrev(TSongNode* p){
        prev = p;
    }
};

