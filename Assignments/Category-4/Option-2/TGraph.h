// TGraph.h
// Directed, weighted graph stored as an adjacency list.
// The vertices form a singly linked list, and each vertex holds a linked list of its outgoing edges.
// Ownership: TGraph owns every TVertex, and each TVertex owns its TEdge objects.
#pragma once
#include <string>
#include "TVertex.h"

// Callback used to visit every vertex without exposing how they are stored.
typedef void (*FGraph)(const TVertex*);

class TGraph {
private:
    TVertex* head;  // TVertex works like a node in a linked list.
    TVertex* tail;
    int size;       // Number of vertices.
    int edgeCount;

public:
    TGraph();
    ~TGraph();

    // The graph owns raw pointers. Copying would cause a double delete.
    TGraph(const TGraph&) = delete;
    TGraph& operator=(const TGraph&) = delete;

    // Linear search on the name, like SearchFor in Submission 2 but without a callback.
    // Time: O(V), Space: O(1)
    TVertex* FindVertex(const std::string& aName) const;

    // Finds a vertex by its 0-based index. Time: O(V), Space: O(1)
    TVertex* FindVertexByIndex(int aIndex) const;

    // Adds a vertex at the tail. Returns the existing vertex if the name is already used.
    // Time: O(V) because of the duplicate check (the insert itself is O(1) thanks to the tail pointer).
    // Space: O(1)
    TVertex* AddVertex(const std::string& aName);

    // Adds ONE directed edge (aFromName -> aToName).
    // Returns false if a vertex is missing or the weight is negative (Dijkstra cannot handle negative weights).
    // Time: O(V) for the two lookups, Space: O(1)
    bool AddEdge(const std::string& aFromName, const std::string& aToName, float aWeight);

    // Time: O(1), Space: O(1)
    int GetSize() const { return size; }
    int GetEdgeCount() const { return edgeCount; }
    bool IsEmpty() const { return size == 0; }
    TVertex* GetFirstVertex() const { return head; }

    // Calls aVisit once for every vertex, in insertion order. Time: O(V), Space: O(1)
    void SeeGraph(FGraph aVisit) const;
};
