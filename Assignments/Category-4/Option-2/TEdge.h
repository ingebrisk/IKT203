#pragma once


struct TVertex;  // forward decleration so other parts of the program can use class that is declared later then itself 

struct TEdge{
    TVertex* destination;
    float weight;
    TEdge* next = nullptr;  
    
    

};


