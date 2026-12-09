// TExpressionParser.h
// Converts an infix expression into a binary expression tree.
//
// Algorithm: Dijkstra's shunting-yard, building the tree directly instead of producing a postfix string. Two stacks are used:
//   - operatorStack: operators, functions and "(" that are waiting for their operands
//   - operandStack:  finished subtrees (TExpressionNode*)
// When an operator is popped, its operand(s) are popped from operandStack and combined into a new subtree, which is pushed back. At the end exactly one subtree remains. The root of the expression tree.
#pragma once
#include <string>
#include "TStack.h"
#include "TQueue.h"
#include "TToken.h"
#include "TExpressionNode.h"
#include "TSymbolTable.h"

class TExpressionParser {
private:
    const TSymbolTable& symbols;

    // Pops one operator/function token, pops its operand(s) and pushes the new subtree.
    // Takes ownership of aOperator. Time: O(1)
    static void BuildSubtree(TToken* aOperator, TStack<TExpressionNode*>& aOperands);

    // True if the operator on top of the stack must be applied before aIncoming is pushed.
    static bool ShouldPopBefore(const TToken* aTop, const TToken* aIncoming);

    // Creates a leaf for a number or variable token. Variables are resolved via the symbol table's Search(). Throws if the variable is undefined. Time: O(log v)
    TExpressionNode* CreateLeaf(const TToken* aToken) const;

    // Frees everything still held by the parser after an error. Time: O(n)
    static void Cleanup(TQueue<TToken*>& aTokens, TStack<TToken*>& aOperators, TStack<TExpressionNode*>& aOperands);

public:
    explicit TExpressionParser(const TSymbolTable& aSymbols) : symbols(aSymbols) {}

    // Parses aExpression and returns the root of a new expression tree (the caller owns it).
    // Throws TCalculatorError on syntax errors or undefined variables (nothing is leaked).
    // Time: O(n) tokens (+ O(log v) per variable lookup), Space: O(n)
    TExpressionNode* Parse(const std::string& aExpression) const;
};
