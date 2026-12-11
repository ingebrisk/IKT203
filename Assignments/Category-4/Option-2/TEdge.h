// TEdge.h
// One directed, weighted connection in a vertex's adjacency list.
#pragma once

class TVertex; // Forward declaration. TVertex includes this file, so we cannot include TVertex.h here.

class TEdge {
private:
    TVertex* destination; // Not owned: the graph owns every vertex.
    float weight;         // Latency / cost of travelling along this edge.
    TEdge* next;          // Next edge in the same adjacency list.

public:
    TEdge(TVertex* aDestination, float aWeight)
        : destination(aDestination), weight(aWeight), next(nullptr) {}

    // Time: O(1), Space: O(1)
    TVertex* GetDestination() const { return destination; }
    float GetWeight() const { return weight; }
    TEdge* GetNext() const { return next; }

    // Only used by TVertex when it links a new edge into its list.
    void SetNext(TEdge* aNext) { next = aNext; }
};
