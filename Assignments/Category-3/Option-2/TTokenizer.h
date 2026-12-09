// TTokenizer.h
// Splits an infix expression string into a queue of tokens.
#pragma once
#include <string>
#include "TQueue.h"
#include "TToken.h"

class TTokenizer {
private:
    // Adds a token to the queue, first inserting an implicit "*" when two tokens are written side by side.
    static void AddToken(TQueue<TToken*>& aTokens, TToken*& aPrevious, TToken* aToken);

    // True if a "-" or "+" at this point must be a sign (unary) rather than a binary operator.
    static bool IsUnaryContext(const TToken* aPrevious);

    // Deletes every token in the queue (used on error). Time: O(n)
    static void DeleteAll(TQueue<TToken*>& aTokens);

public:
    // Converts aExpression to tokens and appends them to aOutTokens.
    // The caller owns the tokens and must delete them.
    // Throws TCalculatorError on invalid input.
    // Time: O(n), Space: O(n) where n is the length of the expression.
    static void Tokenize(const std::string& aExpression, TQueue<TToken*>& aOutTokens);
};
