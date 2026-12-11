// TGraph.cpp
#include "TGraph.h"

TGraph::TGraph() : head(nullptr), tail(nullptr), size(0), edgeCount(0) {}

// Time: O(V + E), Space: O(1)
TGraph::~TGraph() {
    TVertex* current = head;
    while (current != nullptr) {
        TVertex* nextVertex = current->next; // Save the next pointer before deleting the vertex.
        delete current;                       // ~TVertex deletes the vertex's edges.
        current = nextVertex;
    }
    head = nullptr;
    tail = nullptr;
}

// Time: O(V), Space: O(1)
TVertex* TGraph::FindVertex(const std::string& aName) const {
    TVertex* current = head;
    while (current != nullptr) {
        if (current->GetName() == aName) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Time: O(V), Space: O(1)
TVertex* TGraph::FindVertexByIndex(int aIndex) const {
    if (aIndex < 0 || aIndex >= size) {
        return nullptr;
    }
    TVertex* current = head;
    for (int i = 0; i < aIndex; i++) {
        current = current->next;
    }
    return current;
}

// Time: O(V) for the duplicate check, Space: O(1)
TVertex* TGraph::AddVertex(const std::string& aName) {
    TVertex* existing = FindVertex(aName);
    if (existing != nullptr) {
        return existing;
    }

    // The index is the vertex's position, so indices always run from 0 to size - 1.
    TVertex* newVertex = new TVertex(aName, size);
    if (head == nullptr) {
        head = newVertex;
    } else {
        tail->next = newVertex;
    }
    tail = newVertex;
    size++;
    return newVertex;
}

// Time: O(V), Space: O(1)
bool TGraph::AddEdge(const std::string& aFromName, const std::string& aToName, float aWeight) {
    if (aWeight < 0.0f) {
        return false;
    }
    TVertex* fromVertex = FindVertex(aFromName);
    TVertex* toVertex = FindVertex(aToName);
    if (fromVertex == nullptr || toVertex == nullptr) {
        return false;
    }
    // Directed graph. Only add from -> to.
    fromVertex->AddEdge(toVertex, aWeight);
    edgeCount++;
    return true;
}

// Time: O(V), Space: O(1)
void TGraph::SeeGraph(FGraph aVisit) const {
    if (aVisit == nullptr) {
        return;
    }
    TVertex* current = head;
    while (current != nullptr) {
        aVisit(current);
        current = current->next;
    }
}
