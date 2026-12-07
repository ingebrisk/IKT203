#pragma once
#include "TSongNode.h"


typedef void (*FRecentPlayed)(TSong*);

// LIFO, to remember played songs
class TSongStack{
private: 
    TSongNode* front; 
    int size = 0;  

public:

    TSongStack(){
        front = nullptr; 
        size = 0; 
    }

    ~TSongStack(){
        TSongNode* current = front; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();           
            delete current;                             
            current = nextNode;
        }
    }

    // Add in front
    void Push(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        newNode -> SetNext(front);                      // make new node with front as next node 
        front = newNode;                                // set front as the new node. 
        size ++; 
    }

    // Remove from front, simmelar to deque from TSongQueue without dummy or keep track of back node
    TSong* Pop(){
        if( IsEmpty()) return nullptr; 

        TSongNode* frontNode = front;
        TSong* song = frontNode->GetSong(); 

        front = frontNode->GetNext(); 
        delete frontNode; 
        size--; 
        return song; 
    }

     bool IsEmpty(){
        if(front == nullptr) return true; 
        else return false; 
    }

    // simmelar to SearchFor function from task-2. whitout dummy node and criteria. 
    void SeeHistory(FRecentPlayed see){
        TSongNode* current = front; 
        while (current != nullptr){
            see(current -> GetSong()); 
            current = current -> GetNext();
        }        
    }


};



