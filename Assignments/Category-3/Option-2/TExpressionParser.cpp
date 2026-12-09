// TExpressionParser.cpp
// Shunting-yard parser that builds a binary expression tree.
#include "TExpressionParser.h"
#include "TTokenizer.h"
#include "TMathOperations.h"
#include "TCalculatorError.h"

namespace {
    std::string AtPosition(const TToken* aToken) {
        return " at position " + std::to_string(aToken->GetPosition() + 1);
    }
}

bool TExpressionParser::ShouldPopBefore(const TToken* aTop, const TToken* aIncoming) {
    // "(" and functions stay on the stack until their ")" is found
    if (aTop->GetType() != ETokenType::OPERATOR) return false;

    int topPrecedence = TMathOperations::GetPrecedence(aTop->GetText());
    int incomingPrecedence = TMathOperations::GetPrecedence(aIncoming->GetText());

    if (topPrecedence > incomingPrecedence) return true;
    // Equal precedence. Left-associative operators are applied left to right (8-3-2 = (8-3)-2)
    return topPrecedence == incomingPrecedence && !TMathOperations::IsRightAssociative(aIncoming->GetText());
}

void TExpressionParser::BuildSubtree(TToken* aOperator, TStack<TExpressionNode*>& aOperands) {
    const std::string symbol = aOperator->GetText();
    const std::string where = AtPosition(aOperator);
    const ETokenType tokenType = aOperator->GetType();
    delete aOperator; // We have copied what we need from the token

    if (tokenType == ETokenType::FUNCTION || symbol == TMathOperations::UnaryMinus) {
        // One operand (stored as the left child)
        TExpressionNode* operand = aOperands.Pop();
        if (operand == nullptr) {
            std::string shown = (symbol == TMathOperations::UnaryMinus) ? "-" : symbol + "()";
            throw TCalculatorError("Syntax error: missing operand for '" + shown + "'" + where);
        }
        ENodeType nodeType = (tokenType == ETokenType::FUNCTION) ? ENodeType::FUNCTION : ENodeType::UNARY_OPERATOR;
        aOperands.Push(new TExpressionNode(nodeType, symbol, operand, nullptr));
        return;
    }

    // Binary operator. The right operand was pushed last, so it is popped first
    TExpressionNode* right = aOperands.Pop();
    TExpressionNode* left = aOperands.Pop();
    if (left == nullptr || right == nullptr) {
        delete left;
        delete right;
        throw TCalculatorError("Syntax error: missing operand for '" + symbol + "'" + where);
    }
    aOperands.Push(new TExpressionNode(ENodeType::BINARY_OPERATOR, symbol, left, right));
}

TExpressionNode* TExpressionParser::CreateLeaf(const TToken* aToken) const {
    if (aToken->GetType() == ETokenType::NUMBER) {
        return new TExpressionNode(aToken->GetNumberValue(), aToken->GetText());
    }

    // Variable: look up its value in the symbol table (AVL tree search)
    double value = 0.0;
    if (!symbols.Lookup(aToken->GetText(), value)) {
        throw TCalculatorError("Undefined variable '" + aToken->GetText()
            + "'. Define it first with: set " + aToken->GetText() + " = <value>");
    }
    return new TExpressionNode(aToken->GetText(), value);
}

void TExpressionParser::Cleanup(TQueue<TToken*>& aTokens, TStack<TToken*>& aOperators, TStack<TExpressionNode*>& aOperands) {
    while (!aTokens.IsEmpty()) delete aTokens.Dequeue();
    while (!aOperators.IsEmpty()) delete aOperators.Pop();
    while (!aOperands.IsEmpty()) delete aOperands.Pop(); // Deletes each whole subtree
}

TExpressionNode* TExpressionParser::Parse(const std::string& aExpression) const {
    TQueue<TToken*> tokens;
    TStack<TToken*> operators;
    TStack<TExpressionNode*> operands;

    TTokenizer::Tokenize(aExpression, tokens); // Cleans up after itself if it throws

    TToken* current = nullptr; // Token we currently own (not in any container)
    try {
        while (!tokens.IsEmpty()) {
            current = tokens.Dequeue();

            switch (current->GetType()) {
            case ETokenType::NUMBER:
            case ETokenType::IDENTIFIER:
                operands.Push(CreateLeaf(current));
                delete current;
                current = nullptr;
                break;

            case ETokenType::FUNCTION:
            case ETokenType::LEFT_PARENTHESIS:
                operators.Push(current);
                current = nullptr;
                break;

            case ETokenType::OPERATOR:
                // Unary minus is a prefix operator. It never forces anything off the stack
                if (current->GetText() != TMathOperations::UnaryMinus) {
                    while (!operators.IsEmpty() && ShouldPopBefore(operators.Peek(), current)) {
                        BuildSubtree(operators.Pop(), operands);
                    }
                }
                operators.Push(current);
                current = nullptr;
                break;

            case ETokenType::RIGHT_PARENTHESIS:
                // Apply everything inside the parentheses
                while (!operators.IsEmpty() && operators.Peek()->GetType() != ETokenType::LEFT_PARENTHESIS) {
                    BuildSubtree(operators.Pop(), operands);
                }
                if (operators.IsEmpty()) {
                    throw TCalculatorError("Syntax error: unmatched ')'" + AtPosition(current));
                }
                delete operators.Pop(); // Discard the matching "("
                delete current;
                current = nullptr;

                // "ln(...)": the function waiting below the "(" now gets its argument
                if (!operators.IsEmpty() && operators.Peek()->GetType() == ETokenType::FUNCTION) {
                    BuildSubtree(operators.Pop(), operands);
                }
                break;
            }
        }

        // Apply the remaining operators
        while (!operators.IsEmpty()) {
            if (operators.Peek()->GetType() == ETokenType::LEFT_PARENTHESIS) {
                current = operators.Pop();
                throw TCalculatorError("Syntax error: unmatched '('" + AtPosition(current));
            }
            BuildSubtree(operators.Pop(), operands);
        }

        if (operands.IsEmpty()) {
            throw TCalculatorError("Syntax error: empty expression");
        }
        if (operands.GetSize() > 1) {
            throw TCalculatorError("Syntax error: missing operator between values");
        }
        return operands.Pop();
    }
    catch (...) {
        delete current;
        Cleanup(tokens, operators, operands);
        throw;
    }
}
