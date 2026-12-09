// TToken.h
// One lexical unit of an expression (number, name, operator, parenthesis).
#pragma once
#include <string>

enum class ETokenType {
    NUMBER,            // 3.14
    IDENTIFIER,        // x, rate, _tmp1
    FUNCTION,          // ln, log, exp, etc.
    OPERATOR,          // + - * / ^ and unary minus ("neg")
    LEFT_PARENTHESIS,  // (
    RIGHT_PARENTHESIS  // )
};

// Heap-allocated by TTokenizer. The parser takes ownership and deletes each token.
class TToken {
private:
    ETokenType type;
    std::string text;   // Operator symbol, function or variable name
    double numberValue; // Only used when type == NUMBER
    int position;       // Index in the input string (for error messages)

public:
    TToken(ETokenType aType, const std::string& aText, int aPosition, double aNumberValue = 0.0)
        : type(aType), text(aText), numberValue(aNumberValue), position(aPosition) {}

    ETokenType GetType() const { return type; }
    const std::string& GetText() const { return text; }
    double GetNumberValue() const { return numberValue; }
    int GetPosition() const { return position; }
};
