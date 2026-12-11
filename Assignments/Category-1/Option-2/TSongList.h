#pragma once 
#include "TSongNode.h"


// double linked list with dummy node 
class TSongList{
private: 
    TSongNode* head;
    TSongNode* tail;
    int size;

public: 
    // Time: O(1) - no loop and fixed number of assignments
    // Space: O(1)
    TSongList(){
        head = new TSongNode(nullptr); // the dummy node
        tail = head; 
        size = 0; 
    }

    // Time: O(n) - one loop through all the elements 
    // Spcae: O(1)
    ~TSongList(){
        TSongNode* current = head; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();
            delete current->GetSong();                  //delete song before node 
            delete current;                             //delete node
            current = nextNode;
        }
    }

    // Time: O(1), Space: O(1)
    int GetSize() const{
        return size; 
    }

    // Time: O(1), Space: O(1)
    TSongNode* GetFirst() const{
        TSongNode* firstNode = head;
        return firstNode -> GetNext();
    }

    // Time: O(1), Space: O(1)
    TSongNode* GetLast() const{
        if(tail == head){
            return nullptr;
        }
        return tail;
    }

    // Time: O(1) - because we know the tail we do not need to find it 
    // Space: O(1)
    void Append(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        tail -> SetNext(newNode);
        newNode -> SetPrev(tail);
        tail = newNode;
        size++;
    }


};



