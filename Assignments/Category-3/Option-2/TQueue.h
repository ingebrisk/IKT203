// TQueue.h
// Generic FIFO queue built on a singly linked list with head and tail pointers.
// Used by the tokenizer to hand tokens to the parser in reading order.
#pragma once

// The queue does NOT own the data it stores. If T is a pointer type, the caller is responsible for deleting the objects it points to.
template <typename T>
class TQueue {
private:
    class TQueueNode {
    private:
        T data;
        TQueueNode* next;

    public:
        explicit TQueueNode(const T& aData) : data(aData), next(nullptr) {}
        const T& GetData() const { return data; }
        TQueueNode* GetNext() const { return next; }
        void SetNext(TQueueNode* aNext) { next = aNext; }
    };

    TQueueNode* front;
    TQueueNode* back;
    int size;

public:
    // Time: O(1), Space: O(1)
    TQueue() : front(nullptr), back(nullptr), size(0) {}

    // Deletes the nodes only (not the data). Time: O(n), Space: O(1)
    ~TQueue() {
        while (!IsEmpty()) {
            Dequeue();
        }
    }

    TQueue(const TQueue&) = delete;
    TQueue& operator=(const TQueue&) = delete;

    // Adds an item at the back. Time: O(1) thanks to the tail pointer, Space: O(1)
    void Enqueue(const T& aItem) {
        TQueueNode* newNode = new TQueueNode(aItem);
        if (back == nullptr) {
            front = newNode;
        }
        else {
            back->SetNext(newNode);
        }
        back = newNode;
        size++;
    }

    // Removes and returns the front item. Returns T{} if empty. Time: O(1), Space: O(1)
    T Dequeue() {
        if (IsEmpty()) return T{};
        TQueueNode* oldFront = front;
        T item = oldFront->GetData();
        front = oldFront->GetNext();
        if (front == nullptr) back = nullptr;
        delete oldFront;
        size--;
        return item;
    }

    // Time: O(1), Space: O(1)
    T Peek() const {
        if (IsEmpty()) return T{};
        return front->GetData();
    }

    // Time: O(1), Space: O(1)
    bool IsEmpty() const { return front == nullptr; }

    // Time: O(1), Space: O(1)
    int GetSize() const { return size; }
};
