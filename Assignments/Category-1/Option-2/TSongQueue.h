#pragma once
#include "TSongNode.h"

// similar to TSongList. 
class TSongQueue{
private:
    TSongNode* front; 
    TSongNode* back; 
    int size; 

public: 
    // Time: O(1), Space: O(1)
    TSongQueue(){
        front = new TSongNode(nullptr); // dummy node 
        back = front;
        size = 0; 
    }

    // remove node not the song
    // Time: O(n) - loops through once to delete the nodes in the queue
    // Space: O(1)
    ~TSongQueue(){
        TSongNode* current = front; 
        while (current != nullptr){
            TSongNode* nextNode = current->GetNext();           
            delete current;                             
            current = nextNode;
        }
    }

    // the same as append in TSongList
    // Time: O(1) - we know the back so we do not need to search for it, so only a fixed number of steps. 
    // Space: O(1)
    void Enqueue(TSong* addSong){
        TSongNode* newNode = new TSongNode(addSong);
        back -> SetNext(newNode);
        newNode -> SetPrev(back);
        back = newNode;
        size++;
    }

    // Time: O(1), Space: O(1)
    TSong* Dequeue(){
        if (IsEmpty()) return nullptr; 
        
        TSongNode* firstNode = front -> GetNext();
        TSong* song = firstNode->GetSong(); 
        if(firstNode == back){                      // if first node is the same as the back the queue, it is the last song. 
            back = front; 
        }
        front -> SetNext(firstNode->GetNext());     // set next node, before removing the first node in a list (FIFO principles) 
        delete firstNode; 
        size--; 
        return song; 
    }

    // Time: O(1), Space: O(1)
    bool IsEmpty(){
        if (back == front) return true; 
        else return false; 
    }


};



