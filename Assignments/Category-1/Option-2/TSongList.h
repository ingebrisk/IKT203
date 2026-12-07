#pragma once 
#include "TSongNode.h"


// double linked list with dummy node 
class TSongList{
private: 
    TSongNode* head;
    TSongNode* tail;
    int size;

public: 
    TSongList(){
        head = new TSongNode(nullptr); // the dummy node
        tail = head; 
        size = 0; 
    }

    ~TSongList(){
        TSongNode* current = head; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();
            delete current->GetSong();                  //delete song before node 
            delete current;                             //delete node
            current = nextNode;
        }
    }

    int GetSize() const{
        return size; 
    }

    TSongNode* GetFirst() const{
        TSongNode* firstNode = head;
        return firstNode -> GetNext();
    }

    TSongNode* GetLast() const{
        if(tail == head){
            return nullptr;
        }
        return tail;
    }

    void Append(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        tail -> SetNext(newNode);
        newNode -> SetPrev(tail);
        tail = newNode;
        size++;
    }


};



