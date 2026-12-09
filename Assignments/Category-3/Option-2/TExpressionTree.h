// TExpressionTree.h
// Owns a binary expression tree, evaluates it (post-order) and can display it in several forms.
#pragma once
#include <string>
#include <iostream>
#include "TExpressionNode.h"
#include "TSymbolTable.h"

class TExpressionTree {
private:
    TExpressionNode* root; // OWNED: deleted in Clear() / the destructor
    std::string expression;

    // Post-order evaluation. Left subtree, right subtree, then the node itself.
    // If aTrace is not null, every operation is printed in the order it is evaluated.
    // Time: O(n), Space: O(h) recursion stack
    static double EvaluatePostorder(const TExpressionNode* aNode, std::ostream* aTrace);

    // Traversals that write the tree in prefix / infix / postfix notation. Time: O(n)
    static void PreorderRecursive(const TExpressionNode* aNode, std::string& aOut);
    static void InorderRecursive(const TExpressionNode* aNode, std::string& aOut);
    static void PostorderRecursive(const TExpressionNode* aNode, std::string& aOut);

    // Draws the tree top-down with ASCII branches. Time: O(n)
    static void PrintRecursive(std::ostream& aOut, const TExpressionNode* aNode,
                               const std::string& aPrefix, bool aIsLast, bool aIsRoot);

    // Text shown for a node: "+", "ln", "-", "x=10", "3.5"
    static std::string GetLabel(const TExpressionNode* aNode);

    static int CountNodes(const TExpressionNode* aNode);
    static int GetHeight(const TExpressionNode* aNode);

public:
    TExpressionTree() : root(nullptr) {}
    ~TExpressionTree() { Clear(); }

    TExpressionTree(const TExpressionTree&) = delete;
    TExpressionTree& operator=(const TExpressionTree&) = delete;

    // Parses aExpression and replaces the current tree. Variables are looked up in aSymbols.
    // Throws TCalculatorError on failure (the old tree is kept in that case).
    // Time: O(n), Space: O(n)
    void Build(const std::string& aExpression, const TSymbolTable& aSymbols);

    // Deletes the whole tree. Time: O(n)
    void Clear();

    // Evaluates the tree with a post-order traversal. Throws TCalculatorError on math errors.
    // Time: O(n), Space: O(h)
    double Evaluate(std::ostream* aTrace = nullptr) const;

    std::string ToPrefix() const;
    std::string ToInfix() const;
    std::string ToPostfix() const;
    void Print(std::ostream& aOut) const;

    bool IsEmpty() const { return root == nullptr; }
    int GetNodeCount() const { return CountNodes(root); }
    int GetHeight() const { return GetHeight(root); }
    const std::string& GetExpression() const { return expression; }
};
