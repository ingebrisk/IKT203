// TTokenizer.cpp
// Implementation of the expression tokenizer.
#include "TTokenizer.h"
#include "TMathOperations.h"
#include "TCalculatorError.h"
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>

namespace {
    bool IsNameStart(char c) { return std::isalpha(static_cast<unsigned char>(c)) || c == '_'; }
    bool IsNameChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }
    bool IsDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

    // Converts the text of a number to a double without throwing standard exceptions.
    // Very small values that underflow are accepted (they become 0 or close to 0).
    // Time: O(k) for k digits, Space: O(1)
    double ParseNumber(const std::string& aText, int aPosition) {
        errno = 0;
        double value = std::strtod(aText.c_str(), nullptr);
        if (errno == ERANGE && std::isinf(value)) {
            throw TCalculatorError("Math error: number at position " + std::to_string(aPosition + 1)
                + " is too large (the limit is about 1.8e308)");
        }
        return value;
    }

    // Tokens that can end an operand. A number, a variable or a closing parenthesis.
    bool EndsOperand(const TToken* aToken) {
        if (aToken == nullptr) return false;
        ETokenType type = aToken->GetType();
        return type == ETokenType::NUMBER || type == ETokenType::IDENTIFIER
            || type == ETokenType::RIGHT_PARENTHESIS;
    }

    // Tokens that can start an operand.
    bool StartsOperand(const TToken* aToken) {
        ETokenType type = aToken->GetType();
        return type == ETokenType::NUMBER || type == ETokenType::IDENTIFIER
            || type == ETokenType::FUNCTION || type == ETokenType::LEFT_PARENTHESIS;
    }
}

void TTokenizer::AddToken(TQueue<TToken*>& aTokens, TToken*& aPrevious, TToken* aToken) {
    if (EndsOperand(aPrevious) && StartsOperand(aToken)) {
        // Allowed:  2x, 2(x+1), 2ln(x), x(2), (a)(b), (a)2
        // Rejected: "2 3", "x 2", "x y".  Almost certainly typing mistakes
        ETokenType previousType = aPrevious->GetType();
        ETokenType currentType = aToken->GetType();
        bool previousIsValue = previousType == ETokenType::NUMBER || previousType == ETokenType::IDENTIFIER;
        bool isMistake = previousIsValue
            && (currentType == ETokenType::NUMBER
                || (previousType == ETokenType::IDENTIFIER && currentType == ETokenType::IDENTIFIER));

        if (isMistake) {
            int position = aToken->GetPosition();
            delete aToken; // Not added to the queue yet, so we still own it
            throw TCalculatorError("Syntax error: missing operator before position " + std::to_string(position + 1));
        }
        aTokens.Enqueue(new TToken(ETokenType::OPERATOR, "*", aToken->GetPosition()));
    }
    aTokens.Enqueue(aToken);
    aPrevious = aToken;
}

bool TTokenizer::IsUnaryContext(const TToken* aPrevious) {
    return aPrevious == nullptr
        || aPrevious->GetType() == ETokenType::OPERATOR
        || aPrevious->GetType() == ETokenType::LEFT_PARENTHESIS;
}

void TTokenizer::DeleteAll(TQueue<TToken*>& aTokens) {
    while (!aTokens.IsEmpty()) {
        delete aTokens.Dequeue();
    }
}

void TTokenizer::Tokenize(const std::string& aExpression, TQueue<TToken*>& aOutTokens) {
    TToken* previous = nullptr; // Last token added (owned by the queue, only used for context)
    const int length = static_cast<int>(aExpression.length());
    int i = 0;

    try {
        while (i < length) {
            char c = aExpression[i];

            if (std::isspace(static_cast<unsigned char>(c))) {
                i++;
            }
            else if (IsDigit(c) || c == '.') {
                // Number: digits with at most one decimal point, e.g. 42, 3.14, .5
                int start = i;
                bool seenDot = false;
                while (i < length && (IsDigit(aExpression[i]) || aExpression[i] == '.')) {
                    if (aExpression[i] == '.') {
                        if (seenDot) throw TCalculatorError("Syntax error: invalid number at position " + std::to_string(start + 1));
                        seenDot = true;
                    }
                    i++;
                }
                std::string text = aExpression.substr(start, i - start);
                if (text == ".") throw TCalculatorError("Syntax error: invalid number at position " + std::to_string(start + 1));
                AddToken(aOutTokens, previous, new TToken(ETokenType::NUMBER, text, start, ParseNumber(text, start)));
            }
            else if (IsNameStart(c)) {
                // Variable or function name
                int start = i;
                while (i < length && IsNameChar(aExpression[i])) i++;
                std::string name = aExpression.substr(start, i - start);

                if (TMathOperations::IsFunction(name)) {
                    // A function must be followed by "(" so that "ln x + 1" is never ambiguous
                    int next = i;
                    while (next < length && std::isspace(static_cast<unsigned char>(aExpression[next]))) next++;
                    if (next >= length || aExpression[next] != '(') {
                        throw TCalculatorError("Syntax error: function '" + name + "' must be followed by '(', e.g. " + name + "(2)");
                    }
                    AddToken(aOutTokens, previous, new TToken(ETokenType::FUNCTION, name, start));
                }
                else {
                    AddToken(aOutTokens, previous, new TToken(ETokenType::IDENTIFIER, name, start));
                }
            }
            else if (c == '(') {
                AddToken(aOutTokens, previous, new TToken(ETokenType::LEFT_PARENTHESIS, "(", i));
                i++;
            }
            else if (c == ')') {
                AddToken(aOutTokens, previous, new TToken(ETokenType::RIGHT_PARENTHESIS, ")", i));
                i++;
            }
            else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
                std::string symbol(1, c);
                if ((c == '-' || c == '+') && IsUnaryContext(previous)) {
                    // A sign, not a binary operator. Unary plus has no effect, so it is skipped.
                    if (c == '-') {
                        AddToken(aOutTokens, previous, new TToken(ETokenType::OPERATOR, TMathOperations::UnaryMinus, i));
                    }
                }
                else {
                    AddToken(aOutTokens, previous, new TToken(ETokenType::OPERATOR, symbol, i));
                }
                i++;
            }
            else {
                throw TCalculatorError("Syntax error: unexpected character '" + std::string(1, c)
                    + "' at position " + std::to_string(i + 1));
            }
        }
    }
    catch (...) {
        DeleteAll(aOutTokens); // Strong guarantee: no tokens are left behind on failure
        throw;
    }
}
