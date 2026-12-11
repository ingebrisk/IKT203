// TRoutingTable.h
// The result of a one-to-all shortest path search: the cost to every vertex and the previous vertex on its shortest path (used to rebuild the route).
// Arrays are indexed by TVertex::GetIndex(), so every lookup is O(1).
// Memory: the table owns its two arrays, but NOT the vertices (they belong to TGraph).
#pragma once
#include "TVertex.h"

class TRoutingTable {
private:
    float* distances;           // distances[i] = cheapest total cost from the source to vertex i.
    const TVertex** previous;   // previous[i] = vertex before i on the shortest path.
    int vertexCount;
    const TVertex* source;

    // Time: O(1), Space: O(1)
    bool IsValidVertex(const TVertex* aVertex) const;
    // Time: O(1), Space: O(1)
    void Release();

public:
    TRoutingTable();
    ~TRoutingTable();

    // The table owns raw arrays. Copying would cause a double delete.
    TRoutingTable(const TRoutingTable&) = delete;
    TRoutingTable& operator=(const TRoutingTable&) = delete;

    // Clears the table for a new search. Every distance becomes infinity, every previous nullptr.
    // Time: O(V), Space: O(V)
    void Reset(int aVertexCount, const TVertex* aSource);

    // Stores a better route to aVertex. Called by the shortest path algorithm.
    // Time: O(1), Space: O(1)
    void Update(const TVertex* aVertex, float aDistance, const TVertex* aPrevious);

    // Time: O(1), Space: O(1)
    float GetDistance(const TVertex* aVertex) const;
    const TVertex* GetPrevious(const TVertex* aVertex) const;
    bool IsReachable(const TVertex* aVertex) const;
    const TVertex* GetSource() const { return source; }
    bool IsComputed() const { return source != nullptr; }

    // Number of edges on the shortest path. Returns -1 if unreachable.
    // Time: O(V) (walks back along the path), Space: O(1)
    int GetHopCount(const TVertex* aVertex) const;

    // The first vertex after the source on the way to aVertex (what a router calls the "next hop").
    // Returns nullptr for the source itself or for unreachable vertices.
    // Time: O(V), Space: O(1)
    const TVertex* GetNextHop(const TVertex* aVertex) const;
};
