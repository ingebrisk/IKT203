#pragma once 
#include "string"

#include "TEdge.h"

struct TVertex{
    std::string name; 
    TEdge* edges = nullptr; 
    TVertex* next = nullptr;

   /* ~TVertex(){
        TEdge* current = edges; 
        while (current != nullptr){
            TEdge* nextEdge = current->next;           
            delete current;                             
            current = nextEdge;
        }
    }*/

};



