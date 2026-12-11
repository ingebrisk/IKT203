#pragma once
#include "TSong.h"

class TSongNode{
private: 
    TSong* song; 
    TSongNode* next;
    TSongNode* prev; 
public: 
    // Time: O(1) - no loops, and fixed number of assignments
    // Space: O(1)
    TSongNode(TSong* s){
        song = s; 
        next = nullptr; 
        prev = nullptr;
    }

    // Time: O(1), Space: O(1)
    TSong* GetSong(){return song;}

    // Time: O(1), Space: O(1)
    TSongNode* GetNext(){return next;}

    // Time: O(1), Space: O(1)
    TSongNode* GetPrev(){return prev;}

    // Time: O(1), Space: O(1)
    void SetNext(TSongNode* n){
        next = n;
    }

    // Time: O(1), Space: O(1)
    void SetPrev(TSongNode* p){
        prev = p;
    }
};

