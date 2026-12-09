#pragma once

#include "TVertex.h"

typedef void (*FGraph)(TVertex*);

class TGraph{
private: 
    TVertex* head;              //Tvertext is the same as a node in a linked list    
    TVertex* tail; 
    int size; 

public: 

    TGraph(){
        head = nullptr; 
        tail = head; 
        size = 0; 
    }

    ~TGraph(){
        TVertex* currentVertex = head; 
        while (currentVertex != nullptr){
            TVertex* nextVertex = currentVertex->next;
            TEdge* currentEdge = currentVertex->edges;   
            while (currentEdge != nullptr){
                TEdge* nextEdge = currentEdge->next;           
                delete currentEdge;                             
                currentEdge = nextEdge;
            }                           
            delete currentVertex;
            currentVertex = nextVertex;
        }   
    }

    // simmelar to SearchFor in task-2, without callback 
    TVertex* FindVertex(const std::string& aName){
        TVertex* current = head; 
        while ( current != nullptr){
             if ( current->name == aName) {             
                return current;
            }
            current = current->next; 
        }
        return nullptr;
    }

    // O(1) - since we have tail and only need to do a fixed size of assignments. 
    void AddVertex(const std::string& aName){
        TVertex* newVertex = new TVertex{aName};
        if(head == nullptr){
            head = newVertex;
        }else{
            tail->next = newVertex;
        }
        tail = newVertex;
        size ++;
    }

    void AddEdge(const std::string& fromName, const std::string& toName,float aWeight){
        TVertex* fromVertex = FindVertex(fromName);
        TVertex* toVertex  = FindVertex(toName);
        if(fromVertex == nullptr || toVertex == nullptr){
            return;
        }
        TEdge* newEdge = new TEdge{toVertex, aWeight};
        newEdge->next = fromVertex->edges;
        fromVertex->edges = newEdge;
    }

    int GetSize() const{
        return size;
    }

    void SeeGraph(FGraph see){
        TVertex* current = head; 
        while(current != nullptr){
            see(current);
            current = current -> next;
        }
    }

};


