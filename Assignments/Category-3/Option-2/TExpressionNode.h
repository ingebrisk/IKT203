// TExpressionNode.h
// A node in the binary expression tree.
//   Leaf nodes:     numbers and variables (whose value was looked up in the symbol table)
//   Internal nodes: binary operators (two children), unary minus and functions (one child, stored left)
#pragma once
#include <string>

enum class ENodeType {
    NUMBER,
    VARIABLE,
    BINARY_OPERATOR,
    UNARY_OPERATOR,
    FUNCTION
};

class TExpressionNode {
private:
    ENodeType type;
    std::string symbol;    // "+", "ln", "neg", the variable name, or the number as text
    double value;          // Value of a NUMBER or VARIABLE leaf
    TExpressionNode* left;
    TExpressionNode* right;

public:
    // Leaf node: a literal number
    TExpressionNode(double aValue, const std::string& aText)
        : type(ENodeType::NUMBER), symbol(aText), value(aValue), left(nullptr), right(nullptr) {}

    // Leaf node: a variable, with the value found in the symbol table at parse time
    TExpressionNode(const std::string& aName, double aValue)
        : type(ENodeType::VARIABLE), symbol(aName), value(aValue), left(nullptr), right(nullptr) {}

    // Internal node: binary operator, unary operator or function.
    // For one-operand nodes the operand is stored in aLeft and aRight is nullptr.
    TExpressionNode(ENodeType aType, const std::string& aSymbol, TExpressionNode* aLeft, TExpressionNode* aRight)
        : type(aType), symbol(aSymbol), value(0.0), left(aLeft), right(aRight) {}

    // OWNERSHIP: a node owns its children. Deleting a node deletes its whole subtree
    // in post-order (both children are destroyed before the parent is freed).
    // Time: O(size of subtree), Space: O(height)
    ~TExpressionNode() {
        delete left;
        delete right;
    }

    TExpressionNode(const TExpressionNode&) = delete;
    TExpressionNode& operator=(const TExpressionNode&) = delete;

    ENodeType GetType() const { return type; }
    const std::string& GetSymbol() const { return symbol; }
    double GetValue() const { return value; }
    const TExpressionNode* GetLeft() const { return left; }
    const TExpressionNode* GetRight() const { return right; }
    bool IsLeaf() const { return left == nullptr && right == nullptr; }
};
