// TGraphLoader.h
// Connects the provided file reader (StructureReader) to TGraph.
// The reader only parses text. This class decides what to do with each node and edge (Separation of Concerns).
#pragma once
#include <string>
#include "TGraph.h"

class TGraphLoader {
private:
    // The reader's callbacks have no context parameter, so the target graph is kept here while loading.
    static TGraph* targetGraph;
    static int rejectedEdges;

    // FNodeRead callback: creates one vertex. Time: O(V), Space: O(1)
    static bool NodeReader(const int aIndex, const int aTotalCount, const std::string& aNode);

    // FEdgeRead callback: creates ONE directed edge. Time: O(V), Space: O(1)
    static bool EdgeReader(const int aIndex, const int aTotalCount, const std::string& aFromNode, const std::string& aToNode, float aWeight);

public:
    // Reads a directed graph file into aGraph. Returns false if no vertices were loaded.
    // Time: O(V^2 + E*V) because every insert does a linear name lookup, Space: O(V + E)
    static bool LoadFromFile(const std::string& aFilePath, TGraph& aGraph);

    // Number of edges skipped during the last load (unknown vertex or negative weight).
    static int GetRejectedEdges() { return rejectedEdges; }
};
