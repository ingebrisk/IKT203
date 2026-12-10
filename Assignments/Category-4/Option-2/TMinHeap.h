#pragma once
#include "TVertex.h"

// binary min-heap
class TMinHeap{
private:
    struct THeapItem{
        TVertex* city; 
        float distance;
    };

    THeapItem* items;
    int size; 
    int maxCapacity; 

    // O(1) 
    void Swap(int a, int b){
        THeapItem temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    // Time and space: O(log n)
    void HeapIfyUp(int aIndex){
        if(aIndex == 0) return; 

        int parentIndex = (aIndex-1)/2;

        if(items[aIndex].distance < items[parentIndex].distance){
            Swap(aIndex, parentIndex);
            HeapIfyUp(parentIndex);                                 // recursive function
        }
    }

    // Time and space: O(log n)
    void HeapIfyDown(int aIndex){
        int smallest = aIndex;
        int childOne = 2*aIndex + 1;        // 2i+1
        int childTwo = 2*aIndex + 2;        // 2i+2
        
        if (childOne < size && items[childOne].distance < items[smallest].distance){
            smallest = childOne; 
        }

         if (childTwo < size && items[childTwo].distance < items[smallest].distance){
            smallest = childTwo; 
        }

        if(smallest != aIndex){
            Swap(aIndex, smallest);
            HeapIfyDown(smallest);
        }
    }

public: 

    TMinHeap(int aMaxCapacity){
        maxCapacity = aMaxCapacity;
        items = new THeapItem[aMaxCapacity];
        size = 0;
    }

    ~TMinHeap(){
        delete[] items; 
    }
    

};

