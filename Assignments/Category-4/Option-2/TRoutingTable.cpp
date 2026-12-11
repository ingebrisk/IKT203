// TRoutingTable.cpp
#include <limits>
#include "TRoutingTable.h"

static constexpr float Infinity = std::numeric_limits<float>::infinity();

TRoutingTable::TRoutingTable() : distances(nullptr), previous(nullptr), vertexCount(0), source(nullptr) {}

TRoutingTable::~TRoutingTable() {
    Release();
}

// Time: O(1), Space: O(1)
void TRoutingTable::Release() {
    delete[] distances;
    delete[] previous;
    distances = nullptr;
    previous = nullptr;
    vertexCount = 0;
    source = nullptr;
}

// Time: O(1), Space: O(1)
bool TRoutingTable::IsValidVertex(const TVertex* aVertex) const {
    return aVertex != nullptr && aVertex->GetIndex() >= 0 && aVertex->GetIndex() < vertexCount;
}

// Time: O(V), Space: O(V)
void TRoutingTable::Reset(int aVertexCount, const TVertex* aSource) {
    Release();
    if (aVertexCount <= 0) {
        return;
    }
    vertexCount = aVertexCount;
    source = aSource;
    distances = new float[vertexCount];
    previous = new const TVertex*[vertexCount];
    for (int i = 0; i < vertexCount; i++) {
        distances[i] = Infinity;
        previous[i] = nullptr;
    }
}

// Time: O(1), Space: O(1)
void TRoutingTable::Update(const TVertex* aVertex, float aDistance, const TVertex* aPrevious) {
    if (!IsValidVertex(aVertex)) {
        return;
    }
    distances[aVertex->GetIndex()] = aDistance;
    previous[aVertex->GetIndex()] = aPrevious;
}

// Time: O(1), Space: O(1)
float TRoutingTable::GetDistance(const TVertex* aVertex) const {
    return IsValidVertex(aVertex) ? distances[aVertex->GetIndex()] : Infinity;
}

// Time: O(1), Space: O(1)
const TVertex* TRoutingTable::GetPrevious(const TVertex* aVertex) const {
    return IsValidVertex(aVertex) ? previous[aVertex->GetIndex()] : nullptr;
}

// Time: O(1), Space: O(1)
bool TRoutingTable::IsReachable(const TVertex* aVertex) const {
    return GetDistance(aVertex) != Infinity;
}

// Time: O(V), Space: O(1)
int TRoutingTable::GetHopCount(const TVertex* aVertex) const {
    if (!IsReachable(aVertex)) {
        return -1;
    }
    int hops = 0;
    const TVertex* current = aVertex;
    while (current != source) {
        current = GetPrevious(current);
        hops++;
    }
    return hops;
}

// Time: O(V), Space: O(1)
const TVertex* TRoutingTable::GetNextHop(const TVertex* aVertex) const {
    if (!IsReachable(aVertex) || aVertex == source) {
        return nullptr;
    }
    // Walk backwards until the vertex whose previous is the source.
    const TVertex* current = aVertex;
    while (GetPrevious(current) != source) {
        current = GetPrevious(current);
    }
    return current;
}
