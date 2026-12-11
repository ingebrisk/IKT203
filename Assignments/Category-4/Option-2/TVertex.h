// TVertex.h
// A hub in the network. Each vertex owns its own adjacency list of outgoing edges.
#pragma once
#include <string>
#include "TEdge.h"

class TVertex {
private:
    std::string name;
    int index;          // 0-based position in the graph. Used by Dijkstra and the heap for O(1) array lookups.
    TEdge* firstEdge;   // Head of the adjacency list.
    TEdge* lastEdge;    // Tail of the adjacency list, so AddEdge is O(1) and keeps the file order.
    int edgeCount;
    TVertex* next;      // Next vertex in the graph's vertex list.

    // Only TGraph may link vertices together.
    friend class TGraph;

public:
    TVertex(const std::string& aName, int aIndex);
    ~TVertex(); // Deletes every outgoing edge.

    // The vertex owns raw pointers. Copying would cause a double delete.
    TVertex(const TVertex&) = delete;
    TVertex& operator=(const TVertex&) = delete;

    // Time: O(1), Space: O(1)
    void AddEdge(TVertex* aDestination, float aWeight);

    // Time: O(1), Space: O(1)
    const std::string& GetName() const { return name; }
    int GetIndex() const { return index; }
    TEdge* GetFirstEdge() const { return firstEdge; }
    int GetEdgeCount() const { return edgeCount; }
    TVertex* GetNext() const { return next; }
};
