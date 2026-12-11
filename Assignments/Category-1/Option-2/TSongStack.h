#pragma once
#include "TSongNode.h"


typedef void (*FRecentPlayed)(TSong*);

// LIFO, to remember played songs
class TSongStack{
private: 
    TSongNode* front; 
    int size = 0;  

public:
    // Time: O(1), Space: O(1)
    TSongStack(){
        front = nullptr; 
        size = 0; 
    }

    // Time: O(n), Space: O(1)
    ~TSongStack(){
        TSongNode* current = front; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();           
            delete current;                             
            current = nextNode;
        }
    }

    // Add in front
    // Time: O(1), Space: O(1)
    void Push(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        newNode -> SetNext(front);                      // make new node with front as next node 
        front = newNode;                                // set front as the new node. 
        size ++; 
    }

    // Remove from front, simmelar to deque from TSongQueue without dummy or keep track of back node
    // Time: O(1), Space: O(1)
    TSong* Pop(){
        if( IsEmpty()) return nullptr; 

        TSongNode* frontNode = front;
        TSong* song = frontNode->GetSong(); 

        front = frontNode->GetNext(); 
        delete frontNode; 
        size--; 
        return song; 
    }

    // Time: O(1), Space: O(1)
     bool IsEmpty(){
        if(front == nullptr) return true; 
        else return false; 
    }

    // simmelar to SearchFor function from task-2. whitout dummy node and criteria. 
    // Time: O(n) - visit every node once to show the lisening history (assuming it gets a function that is O(1), if function given is O(n) it would be O(n^2)). 
    // Space: O(1)
    void SeeHistory(FRecentPlayed see){
        TSongNode* current = front; 
        while (current != nullptr){
            see(current -> GetSong()); 
            current = current -> GetNext();
        }        
    }


};



