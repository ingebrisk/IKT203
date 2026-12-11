// TDijkstra.cpp
#include <chrono>
#include "TDijkstra.h"
#include "TMinHeap.h"

TDijkstraSummary TDijkstra::Run(const TGraph& aGraph, const TVertex* aSource, TRoutingTable& aTable) {
    TDijkstraSummary summary;
    auto startTime = std::chrono::high_resolution_clock::now();

    const int vertexCount = aGraph.GetSize();
    aTable.Reset(vertexCount, aSource);
    if (aSource == nullptr || vertexCount == 0) {
        return summary;
    }

    // settled[i] is true when the shortest distance to vertex i is final.
    bool* settled = new bool[vertexCount];
    for (int i = 0; i < vertexCount; i++) {
        settled[i] = false;
    }

    TMinHeap heap(vertexCount);
    aTable.Update(aSource, 0.0f, nullptr);
    heap.Insert(aSource, 0.0f);
    summary.heapInserts++;

    while (!heap.IsEmpty()) {
        // Greedy step: the unsettled vertex with the smallest distance can never get a cheaper route because all edge weights are non-negative.
        THeapItem current = heap.ExtractMin();
        const TVertex* city = current.city;
        settled[city->GetIndex()] = true;
        summary.settledVertices++;

        for (TEdge* edge = city->GetFirstEdge(); edge != nullptr; edge = edge->GetNext()) {
            summary.edgesExamined++;
            const TVertex* neighbour = edge->GetDestination();
            if (settled[neighbour->GetIndex()]) {
                continue;
            }

            // Relaxation: is it cheaper to reach the neighbour through this city?
            float newDistance = current.distance + edge->GetWeight();
            if (newDistance < aTable.GetDistance(neighbour)) {
                aTable.Update(neighbour, newDistance, city);
                summary.relaxations++;

                if (heap.Contains(neighbour)) {
                    heap.DecreaseKey(neighbour, newDistance);
                    summary.heapDecreaseKeys++;
                } else {
                    heap.Insert(neighbour, newDistance);
                    summary.heapInserts++;
                }
            }
        }
    }

    delete[] settled;

    auto endTime = std::chrono::high_resolution_clock::now();
    summary.timeSpentMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    return summary;
}
