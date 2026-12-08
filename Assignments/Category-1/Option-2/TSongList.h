#pragma once 
#include "TSongNode.h"


// double linked list with dummy node 
class TSongList{
private: 
    TSongNode* head;
    TSongNode* tail;
    int size;

public: 
    // O(1) - no loop and fixed number of assignments
    TSongList(){
        head = new TSongNode(nullptr); // the dummy node
        tail = head; 
        size = 0; 
    }

    //O(n) - one loop through all the elements 
    ~TSongList(){
        TSongNode* current = head; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();
            delete current->GetSong();                  //delete song before node 
            delete current;                             //delete node
            current = nextNode;
        }
    }

    // O(1)
    int GetSize() const{
        return size; 
    }

    // O(1)
    TSongNode* GetFirst() const{
        TSongNode* firstNode = head;
        return firstNode -> GetNext();
    }

    // O(1)
    TSongNode* GetLast() const{
        if(tail == head){
            return nullptr;
        }
        return tail;
    }

    // O(1) - because we know the tail we do not need to find it 
    void Append(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        tail -> SetNext(newNode);
        newNode -> SetPrev(tail);
        tail = newNode;
        size++;
    }


};



