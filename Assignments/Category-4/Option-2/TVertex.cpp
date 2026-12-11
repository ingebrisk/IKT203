// TVertex.cpp
#include "TVertex.h"

TVertex::TVertex(const std::string& aName, int aIndex)
    : name(aName), index(aIndex), firstEdge(nullptr), lastEdge(nullptr), edgeCount(0), next(nullptr) {}

// Time: O(E_v) where E_v is the number of outgoing edges, Space: O(1)
TVertex::~TVertex() {
    TEdge* current = firstEdge;
    while (current != nullptr) {
        TEdge* nextEdge = current->GetNext(); // Save the next pointer before deleting the edge.
        delete current;
        current = nextEdge;
    }
    firstEdge = nullptr;
    lastEdge = nullptr;
}

// Time: O(1), Space: O(1)
void TVertex::AddEdge(TVertex* aDestination, float aWeight) {
    TEdge* newEdge = new TEdge(aDestination, aWeight);
    if (firstEdge == nullptr) {
        firstEdge = newEdge;
    } else {
        lastEdge->SetNext(newEdge);
    }
    lastEdge = newEdge;
    edgeCount++;
}
