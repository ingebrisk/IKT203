// TDijkstra.h
// Dijkstra's one-to-all shortest path algorithm.
// The algorithm is kept apart from the graph and from the UI to follow Separation of Concerns.
#pragma once
#include "TGraph.h"
#include "TRoutingTable.h"

// Performance numbers from one run, in the same spirit as OperationSummary from Submission 6.
struct TDijkstraSummary {
    int settledVertices = 0;    // Vertices taken out of the heap.
    int edgesExamined = 0;      // Edges looked at while expanding settled vertices.
    int relaxations = 0;        // Times a shorter route was found.
    int heapInserts = 0;
    int heapDecreaseKeys = 0;
    double timeSpentMs = 0.0;
};

class TDijkstra {
public:
    // Fills aTable with the cheapest cost and previous vertex for every vertex reachable from aSource.
    // Time: O((V + E) log V)
    //   - every vertex is inserted into and extracted from the heap at most once: O(V log V)
    //   - every edge can cause at most one DecreaseKey:                         O(E log V)
    // Space: O(V) for the heap, the settled array and the routing table.
    // Requires non-negative edge weights (TGraph::AddEdge rejects negative weights).
    static TDijkstraSummary Run(const TGraph& aGraph, const TVertex* aSource, TRoutingTable& aTable);
};
