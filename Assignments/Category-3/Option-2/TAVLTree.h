// TAVLTree.h
// Generic self-balancing AVL tree (insert + search).
// Used as the symbol table of the calculator. key = variable name, data = TVariable*.
#pragma once
#include <iostream>
#include <string>
#include <algorithm>

// Callback used by the traversals. The void* context lets the caller pass any state it needs (the "context pointer" technique from Submission 1).
template <typename KeyType, typename DataType>
using FAVLVisit = void (*)(const KeyType& aKey, DataType* aData, void* aContext);

// OWNERSHIP: The tree OWNS the data objects inserted into it.
// Every DataType* passed to Insert() must be allocated with "new", and it is deleted by the tree (when replaced or in the destructor).
template <typename KeyType, typename DataType>
class TAVLTree {
private:
    // Internal node type. It is a private member of the tree, so only the tree itself can create or modify nodes.
    class TAVLNode {
    private:
        KeyType key;
        DataType* data;
        TAVLNode* left;
        TAVLNode* right;
        int height; // Height of the subtree rooted here (a leaf has height 1)

    public:
        TAVLNode(const KeyType& aKey, DataType* aData)
            : key(aKey), data(aData), left(nullptr), right(nullptr), height(1) {}

        const KeyType& GetKey() const { return key; }
        DataType* GetData() const { return data; }
        TAVLNode* GetLeft() const { return left; }
        TAVLNode* GetRight() const { return right; }
        int GetHeight() const { return height; }

        void SetData(DataType* aData) { data = aData; }
        void SetLeft(TAVLNode* aLeft) { left = aLeft; }
        void SetRight(TAVLNode* aRight) { right = aRight; }
        void SetHeight(int aHeight) { height = aHeight; }
    };

    TAVLNode* root;
    int count;

    // Helpers

    // Height of a (possibly empty) subtree. Time: O(1), Space: O(1)
    static int GetHeight(const TAVLNode* aNode) {
        return aNode ? aNode->GetHeight() : 0;
    }

    // Balance factor = height(left) - height(right). Time: O(1), Space: O(1)
    static int GetBalanceFactor(const TAVLNode* aNode) {
        return aNode ? GetHeight(aNode->GetLeft()) - GetHeight(aNode->GetRight()) : 0;
    }

    // Time: O(1), Space: O(1)
    static void UpdateHeight(TAVLNode* aNode) {
        aNode->SetHeight(1 + std::max(GetHeight(aNode->GetLeft()), GetHeight(aNode->GetRight())));
    }

    // Rotations
    // Time: O(1), Space: O(1)
    static TAVLNode* RotateRight(TAVLNode* y) {
        TAVLNode* x = y->GetLeft();
        TAVLNode* b = x->GetRight();
        x->SetRight(y);
        y->SetLeft(b);
        UpdateHeight(y); // y is now below x, so update it first
        UpdateHeight(x);
        return x;
    }

    // Time: O(1), Space: O(1)
    static TAVLNode* RotateLeft(TAVLNode* x) {
        TAVLNode* y = x->GetRight();
        TAVLNode* b = y->GetLeft();
        y->SetLeft(x);
        x->SetRight(b);
        UpdateHeight(x);
        UpdateHeight(y);
        return y;
    }

    // Left-Left case. The left child is left-heavy -> one right rotation. Time: O(1)
    static TAVLNode* RotateLL(TAVLNode* aNode) { return RotateRight(aNode); }

    // Right-Right case. The right child is right-heavy -> one left rotation. Time: O(1)
    static TAVLNode* RotateRR(TAVLNode* aNode) { return RotateLeft(aNode); }

    // Left-Right case. Rotate the left child left, then this node right. Time: O(1)
    static TAVLNode* RotateLR(TAVLNode* aNode) {
        aNode->SetLeft(RotateLeft(aNode->GetLeft()));
        return RotateRight(aNode);
    }

    // Right-Left case. Rotate the right child right, then this node left. Time: O(1)
    static TAVLNode* RotateRL(TAVLNode* aNode) {
        aNode->SetRight(RotateRight(aNode->GetRight()));
        return RotateLeft(aNode);
    }

    // Restores the AVL property at aNode and returns the new subtree root.
    // Time: O(1), Space: O(1)
    static TAVLNode* Rebalance(TAVLNode* aNode) {
        UpdateHeight(aNode);
        int balance = GetBalanceFactor(aNode);

        if (balance > 1) { // Left side too tall
            if (GetBalanceFactor(aNode->GetLeft()) >= 0) return RotateLL(aNode);
            return RotateLR(aNode);
        }
        if (balance < -1) { // Right side too tall
            if (GetBalanceFactor(aNode->GetRight()) <= 0) return RotateRR(aNode);
            return RotateRL(aNode);
        }
        return aNode; // Already balanced
    }

    // Recursive insert. Sets aInserted to false if the key already existed (data replaced).
    // Time: O(log n), Space: O(log n) for the recursion stack
    TAVLNode* InsertRecursive(TAVLNode* aNode, const KeyType& aKey, DataType* aData, bool& aInserted) {
        if (aNode == nullptr) {
            aInserted = true;
            return new TAVLNode(aKey, aData);
        }

        if (aKey < aNode->GetKey()) {
            aNode->SetLeft(InsertRecursive(aNode->GetLeft(), aKey, aData, aInserted));
        }
        else if (aNode->GetKey() < aKey) {
            aNode->SetRight(InsertRecursive(aNode->GetRight(), aKey, aData, aInserted));
        }
        else {
            // Duplicate key: replace the data. The tree owns the old object, so delete it.
            if (aNode->GetData() != aData) {
                delete aNode->GetData();
                aNode->SetData(aData);
            }
            aInserted = false;
            return aNode; // Structure unchanged, no rebalancing needed
        }

        return Rebalance(aNode);
    }

    // Post-order deletion: children first, then the node and its data. Time: O(n), Space: O(h)
    static void DestroyRecursive(TAVLNode* aNode) {
        if (aNode == nullptr) return;
        DestroyRecursive(aNode->GetLeft());
        DestroyRecursive(aNode->GetRight());
        delete aNode->GetData();
        delete aNode;
    }

    // In-order (sorted) traversal. Time: O(n), Space: O(h)
    static void InorderRecursive(const TAVLNode* aNode, FAVLVisit<KeyType, DataType> aVisit, void* aContext) {
        if (aNode == nullptr) return;
        InorderRecursive(aNode->GetLeft(), aVisit, aContext);
        aVisit(aNode->GetKey(), aNode->GetData(), aContext);
        InorderRecursive(aNode->GetRight(), aVisit, aContext);
    }

    // Prints the tree sideways (root on the left, right subtree on top). Time: O(n), Space: O(h)
    static void PrintRecursive(std::ostream& aOut, const TAVLNode* aNode, const std::string& aIndent) {
        if (aNode == nullptr) return;
        PrintRecursive(aOut, aNode->GetRight(), aIndent + "        ");
        aOut << aIndent << aNode->GetKey()
             << " (h=" << aNode->GetHeight() << ", bf=" << GetBalanceFactor(aNode) << ")\n";
        PrintRecursive(aOut, aNode->GetLeft(), aIndent + "        ");
    }

public:
    // Time: O(1), Space: O(1)
    TAVLTree() : root(nullptr), count(0) {}

    // The owning class deletes every node and every data object. Time: O(n)
    ~TAVLTree() {
        DestroyRecursive(root);
    }

    // The tree owns raw memory, so copying is disabled (rule of three).
    TAVLTree(const TAVLTree&) = delete;
    TAVLTree& operator=(const TAVLTree&) = delete;

    // Inserts (key, data). The tree takes ownership of aData.
    // If the key exists, the old data is deleted and replaced. Returns true if a new key was added.
    // Time: O(log n), Space: O(log n)
    bool Insert(const KeyType& aKey, DataType* aData) {
        bool inserted = false;
        root = InsertRecursive(root, aKey, aData, inserted);
        if (inserted) count++;
        return inserted;
    }

    // Returns the data stored under aKey, or nullptr if the key is not found.
    // Iterative, because the AVL height is guaranteed to be O(log n). Time: O(log n), Space: O(1)
    DataType* Search(const KeyType& aKey) const {
        const TAVLNode* current = root;
        while (current != nullptr) {
            if (aKey < current->GetKey()) current = current->GetLeft();
            else if (current->GetKey() < aKey) current = current->GetRight();
            else return current->GetData();
        }
        return nullptr;
    }

    // Visits all entries in sorted key order. Time: O(n), Space: O(log n)
    void TraverseInorder(FAVLVisit<KeyType, DataType> aVisit, void* aContext) const {
        InorderRecursive(root, aVisit, aContext);
    }

    // Prints the tree structure with heights and balance factors. Time: O(n)
    void PrintStructure(std::ostream& aOut) const {
        if (root == nullptr) {
            aOut << "(empty tree)\n";
            return;
        }
        PrintRecursive(aOut, root, "");
    }

    // Time: O(1)
    int GetCount() const { return count; }

    // Time: O(1)
    int GetTreeHeight() const { return GetHeight(root); }
};
