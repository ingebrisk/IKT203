// TExpressionTree.cpp
// Evaluation and display of the binary expression tree.
#include "TExpressionTree.h"
#include "TExpressionParser.h"
#include "TMathOperations.h"
#include "TCalculatorError.h"
#include <cmath>
#include <algorithm>

void TExpressionTree::Build(const std::string& aExpression, const TSymbolTable& aSymbols) {
    TExpressionParser parser(aSymbols);
    TExpressionNode* newRoot = parser.Parse(aExpression); // Throws before we touch the old tree
    Clear();
    root = newRoot;
    expression = aExpression;
}

void TExpressionTree::Clear() {
    delete root; // The node destructor deletes the whole tree in post-order
    root = nullptr;
    expression.clear();
}

double TExpressionTree::Evaluate(std::ostream* aTrace) const {
    if (root == nullptr) throw TCalculatorError("Nothing to evaluate: the tree is empty");
    return EvaluatePostorder(root, aTrace);
}

double TExpressionTree::EvaluatePostorder(const TExpressionNode* aNode, std::ostream* aTrace) {
    // Base case. Leaves already hold their value (variables were looked up while parsing)
    if (aNode->GetType() == ENodeType::NUMBER || aNode->GetType() == ENodeType::VARIABLE) {
        return aNode->GetValue();
    }

    // 1) Left subtree, 2) right subtree, 3) the node itself -> post-order
    double leftValue = EvaluatePostorder(aNode->GetLeft(), aTrace);
    double result = 0.0;

    if (aNode->GetType() == ENodeType::BINARY_OPERATOR) {
        double rightValue = EvaluatePostorder(aNode->GetRight(), aTrace);
        result = TMathOperations::ApplyBinary(aNode->GetSymbol(), leftValue, rightValue);
        if (aTrace) {
            *aTrace << "  " << TMathOperations::FormatNumber(leftValue) << " " << aNode->GetSymbol() << " "
                    << TMathOperations::FormatNumber(rightValue) << " = " << TMathOperations::FormatNumber(result) << "\n";
        }
    }
    else {
        // Unary minus or function. Single operand in the left child
        result = TMathOperations::ApplyUnary(aNode->GetSymbol(), leftValue);
        if (aTrace) {
            *aTrace << "  " << GetLabel(aNode) << "(" << TMathOperations::FormatNumber(leftValue) << ") = "
                    << TMathOperations::FormatNumber(result) << "\n";
        }
    }

    if (!std::isfinite(result)) {
        throw TCalculatorError("Math error: result of '" + GetLabel(aNode) + "' is out of range");
    }
    return result;
}

std::string TExpressionTree::GetLabel(const TExpressionNode* aNode) {
    switch (aNode->GetType()) {
    case ENodeType::VARIABLE:
        return aNode->GetSymbol() + "=" + TMathOperations::FormatNumber(aNode->GetValue());
    case ENodeType::UNARY_OPERATOR:
        return "-";
    default:
        return aNode->GetSymbol();
    }
}

// Prefix (Polish) notation: node, left, right. Time: O(n)
void TExpressionTree::PreorderRecursive(const TExpressionNode* aNode, std::string& aOut) {
    if (aNode == nullptr) return;
    if (!aOut.empty()) aOut += " ";
    aOut += aNode->GetSymbol(); // Unary minus is written "neg" so it is not confused with binary '-'
    PreorderRecursive(aNode->GetLeft(), aOut);
    PreorderRecursive(aNode->GetRight(), aOut);
}

// Fully parenthesized infix: (left op right). Time: O(n)
void TExpressionTree::InorderRecursive(const TExpressionNode* aNode, std::string& aOut) {
    if (aNode == nullptr) return;
    switch (aNode->GetType()) {
    case ENodeType::NUMBER:
    case ENodeType::VARIABLE:
        aOut += aNode->GetSymbol();
        break;
    case ENodeType::FUNCTION:
        aOut += aNode->GetSymbol() + "(";
        InorderRecursive(aNode->GetLeft(), aOut);
        aOut += ")";
        break;
    case ENodeType::UNARY_OPERATOR:
        aOut += "(-";
        InorderRecursive(aNode->GetLeft(), aOut);
        aOut += ")";
        break;
    case ENodeType::BINARY_OPERATOR:
        aOut += "(";
        InorderRecursive(aNode->GetLeft(), aOut);
        aOut += " " + aNode->GetSymbol() + " ";
        InorderRecursive(aNode->GetRight(), aOut);
        aOut += ")";
        break;
    }
}

// Postfix (Reverse Polish) notation: left, right, node. Same order as evaluation. Time: O(n)
void TExpressionTree::PostorderRecursive(const TExpressionNode* aNode, std::string& aOut) {
    if (aNode == nullptr) return;
    PostorderRecursive(aNode->GetLeft(), aOut);
    PostorderRecursive(aNode->GetRight(), aOut);
    if (!aOut.empty()) aOut += " ";
    aOut += aNode->GetSymbol();
}

std::string TExpressionTree::ToPrefix() const {
    std::string out;
    PreorderRecursive(root, out);
    return out;
}

std::string TExpressionTree::ToInfix() const {
    std::string out;
    InorderRecursive(root, out);
    return out;
}

std::string TExpressionTree::ToPostfix() const {
    std::string out;
    PostorderRecursive(root, out);
    return out;
}

void TExpressionTree::PrintRecursive(std::ostream& aOut, const TExpressionNode* aNode,
                                     const std::string& aPrefix, bool aIsLast, bool aIsRoot) {
    if (aNode == nullptr) return;

    aOut << aPrefix;
    if (!aIsRoot) aOut << (aIsLast ? "`-- " : "|-- ");
    aOut << GetLabel(aNode) << "\n";

    std::string childPrefix = aPrefix + (aIsRoot ? "" : (aIsLast ? "    " : "|   "));
    const TExpressionNode* left = aNode->GetLeft();
    const TExpressionNode* right = aNode->GetRight();
    if (left) PrintRecursive(aOut, left, childPrefix, right == nullptr, false);
    if (right) PrintRecursive(aOut, right, childPrefix, true, false);
}

void TExpressionTree::Print(std::ostream& aOut) const {
    if (root == nullptr) {
        aOut << "(empty tree)\n";
        return;
    }
    PrintRecursive(aOut, root, "", true, true);
}

int TExpressionTree::CountNodes(const TExpressionNode* aNode) {
    if (aNode == nullptr) return 0;
    return 1 + CountNodes(aNode->GetLeft()) + CountNodes(aNode->GetRight());
}

int TExpressionTree::GetHeight(const TExpressionNode* aNode) {
    if (aNode == nullptr) return 0;
    return 1 + std::max(GetHeight(aNode->GetLeft()), GetHeight(aNode->GetRight()));
}
