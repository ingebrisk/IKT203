// TMinHeap.h
// Indexed binary min-heap. Prioritized by the total routing cost from the source.
//
// The heap is stored in an array where the children of item i are at 2i+1 and 2i+2 and the parent of item i is at (i-1)/2.
//
// "Indexed" means the heap also remembers WHERE each vertex is in the array.
// This makes Contains() O(1) and lets Dijkstra lower a vertex's priority (DecreaseKey) in O(log n) instead of inserting duplicates. The heap therefore never holds more than V items.
//
// Memory: the heap does NOT own the vertices. It only stores pointers to vertices owned by TGraph.
#pragma once
#include "TVertex.h"

// One entry in the heap: a vertex and its current tentative distance from the source.
struct THeapItem {
    const TVertex* city;
    float distance;
};

class TMinHeap {
private:
    THeapItem* items;   // The binary heap itself.
    int* positions;     // positions[vertexIndex] = index in items, or -1 if the vertex is not in the heap.
    int size;
    int maxCapacity;

    // Swaps two items and keeps the positions array in sync. Time: O(1), Space: O(1)
    void Swap(int a, int b) {
        THeapItem temp = items[a];
        items[a] = items[b];
        items[b] = temp;
        positions[items[a].city->GetIndex()] = a;
        positions[items[b].city->GetIndex()] = b;
    }

    // Moves an item up until its parent is smaller.
    // Time: O(log n), Space: O(log n) because it is recursive
    void HeapIfyUp(int aIndex) {
        if (aIndex == 0) return;

        int parentIndex = (aIndex - 1) / 2;

        if (items[aIndex].distance < items[parentIndex].distance) {
            Swap(aIndex, parentIndex);
            HeapIfyUp(parentIndex);                                 // recursive function
        }
    }

    // Moves an item down until both children are larger.
    // Time: O(log n), Space: O(log n) because it is recursive
    void HeapIfyDown(int aIndex) {
        int smallest = aIndex;
        int childOne = 2 * aIndex + 1;        // 2i+1
        int childTwo = 2 * aIndex + 2;        // 2i+2

        if (childOne < size && items[childOne].distance < items[smallest].distance) {
            smallest = childOne;
        }

        if (childTwo < size && items[childTwo].distance < items[smallest].distance) {
            smallest = childTwo;
        }

        if (smallest != aIndex) {
            Swap(aIndex, smallest);
            HeapIfyDown(smallest);
        }
    }

    // A vertex index can be used in the positions array only if it is inside the capacity.
    // Time: O(1), Space: O(1)
    bool IsValidVertex(const TVertex* aCity) const {
        return aCity != nullptr && aCity->GetIndex() >= 0 && aCity->GetIndex() < maxCapacity;
    }

public:

    // aMaxCapacity must be at least the number of vertices in the graph.
    // Time: O(n), Space: O(n)
    explicit TMinHeap(int aMaxCapacity) {
        maxCapacity = aMaxCapacity > 0 ? aMaxCapacity : 1;
        items = new THeapItem[maxCapacity];
        positions = new int[maxCapacity];
        for (int i = 0; i < maxCapacity; i++) {
            positions[i] = -1;
        }
        size = 0;
    }

    ~TMinHeap() {
        delete[] items;
        delete[] positions;
    }

    // The heap owns raw arrays, so copying would cause a double delete.
    TMinHeap(const TMinHeap&) = delete;
    TMinHeap& operator=(const TMinHeap&) = delete;

    // Time: O(1), Space: O(1)
    bool IsEmpty() const { return size == 0; }
    int GetSize() const { return size; }

    // Time: O(1), Space: O(1)
    bool Contains(const TVertex* aCity) const {
        return IsValidVertex(aCity) && positions[aCity->GetIndex()] != -1;
    }

    // Adds a new vertex. Returns false if the heap is full or the vertex is already in it.
    // Time: O(log n), Space: O(log n)
    bool Insert(const TVertex* aCity, float aDistance) {
        if (!IsValidVertex(aCity) || size >= maxCapacity || Contains(aCity)) {
            return false;
        }
        items[size] = THeapItem{ aCity, aDistance };
        positions[aCity->GetIndex()] = size;
        size++;
        HeapIfyUp(size - 1);
        return true;
    }

    // Lowers the priority of a vertex that is already in the heap.
    // Returns false if the vertex is not in the heap or the new distance is not smaller.
    // Time: O(log n), Space: O(log n)
    bool DecreaseKey(const TVertex* aCity, float aNewDistance) {
        if (!Contains(aCity)) {
            return false;
        }
        int index = positions[aCity->GetIndex()];
        if (aNewDistance >= items[index].distance) {
            return false;
        }
        items[index].distance = aNewDistance;
        HeapIfyUp(index); // A smaller key can only move up.
        return true;
    }

    // Removes and returns the item with the smallest distance.
    // Returns { nullptr, 0 } if the heap is empty.
    // Time: O(log n), Space: O(log n)
    THeapItem ExtractMin() {
        if (IsEmpty()) {
            return THeapItem{ nullptr, 0.0f };
        }
        THeapItem minItem = items[0];
        Swap(0, size - 1);                          // Move the last item to the root.
        size--;
        positions[minItem.city->GetIndex()] = -1;   // The old root is no longer in the heap.
        if (size > 0) {
            HeapIfyDown(0);
        }
        return minItem;
    }
};
