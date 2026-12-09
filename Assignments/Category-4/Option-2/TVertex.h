#pragma once 
#include "string"

#include "TEdge.h"

struct TVertex{
    std::string name; 
    TEdge* edges = nullptr; 
    TVertex* next = nullptr;
};



