// TGraphLoader.cpp
#include "TGraphLoader.h"
#include "StructureReader.h"
#include "DebugUtils.h"

TGraph* TGraphLoader::targetGraph = nullptr;
int TGraphLoader::rejectedEdges = 0;

// Time: O(V), Space: O(1)
bool TGraphLoader::NodeReader(const int /*aIndex*/, const int /*aTotalCount*/, const std::string& aNode) {
    if (targetGraph == nullptr) {
        return false;
    }
    targetGraph->AddVertex(aNode);
    return true;
}

// Time: O(V), Space: O(1)
bool TGraphLoader::EdgeReader(const int aIndex, const int, const std::string& aFromNode, const std::string& aToNode, float aWeight) {
    if (targetGraph == nullptr) {
        return false;
    }
    if (!targetGraph->AddEdge(aFromNode, aToNode, aWeight)) {
        rejectedEdges++;
        debugText(Debug::ELevel::Warning, "Edge {} skipped: {} -> {} ({})", aIndex, aFromNode, aToNode, aWeight);
    }
    return true; // Keep reading even if one edge was bad.
}

bool TGraphLoader::LoadFromFile(const std::string& aFilePath, TGraph& aGraph) {
    targetGraph = &aGraph;
    rejectedEdges = 0;

    ReadGraphFromFile(aFilePath, &TGraphLoader::NodeReader, &TGraphLoader::EdgeReader);

    targetGraph = nullptr; // Do not keep a pointer to a graph we no longer use.
    return !aGraph.IsEmpty();
}
