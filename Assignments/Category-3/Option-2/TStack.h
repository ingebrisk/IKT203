// TStack.h
// Generic LIFO stack built on a singly linked list.
// Used by the shunting-yard parser (operator stack and operand stack).
#pragma once

// The stack does NOT own the data it stores. If T is a pointer type, the caller is responsible for deleting the objects it points to.
template <typename T>
class TStack {
private:
    // Internal node type. Private to the stack.
    class TStackNode {
    private:
        T data;
        TStackNode* next;

    public:
        TStackNode(const T& aData, TStackNode* aNext) : data(aData), next(aNext) {}
        const T& GetData() const { return data; }
        TStackNode* GetNext() const { return next; }
    };

    TStackNode* top;
    int size;

public:
    // Time: O(1), Space: O(1)
    TStack() : top(nullptr), size(0) {}

    // Deletes the nodes only (not the data). Time: O(n), Space: O(1)
    ~TStack() {
        while (!IsEmpty()) {
            Pop();
        }
    }

    // The stack manages raw memory, so copying is disabled.
    TStack(const TStack&) = delete;
    TStack& operator=(const TStack&) = delete;

    // Time: O(1), Space: O(1)
    void Push(const T& aItem) {
        top = new TStackNode(aItem, top);
        size++;
    }

    // Removes and returns the top item. Returns T{} if empty.
    // Time: O(1), Space: O(1)
    T Pop() {
        if (IsEmpty()) return T{};
        TStackNode* oldTop = top;
        T item = oldTop->GetData();
        top = oldTop->GetNext();
        delete oldTop;
        size--;
        return item;
    }

    // Returns the top item without removing it. Returns T{} if empty.
    // Time: O(1), Space: O(1)
    T Peek() const {
        if (IsEmpty()) return T{};
        return top->GetData();
    }

    // Time: O(1), Space: O(1)
    bool IsEmpty() const { return top == nullptr; }

    // Time: O(1), Space: O(1)
    int GetSize() const { return size; }
};
