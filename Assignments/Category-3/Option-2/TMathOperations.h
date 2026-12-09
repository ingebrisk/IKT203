// TMathOperations.h 
// Single source of truth for operators and functions.
// Both the parser (precedence, associativity) and the evaluator (applying an operator) use this class, so the rules are never duplicated (DRY).
#pragma once
#include <string>

class TMathOperations {
public:
    // Name used for the unary minus operator inside tokens and tree nodes.
    static const std::string UnaryMinus;

    // True for the binary operators + - * / ^. Time: O(1)
    static bool IsBinaryOperator(const std::string& aSymbol);

    // True for supported function names (ln, log, exp, sqrt, sin, cos, tan, abs). Time: O(1)
    static bool IsFunction(const std::string& aName);

    // Higher value binds tighter: + - (1) < * / (2) < unary minus (3) < ^ (4). Time: O(1)
    static int GetPrecedence(const std::string& aOperator);

    // Only ^ and unary minus are right-associative: 2^3^2 = 2^(3^2). Time: O(1)
    static bool IsRightAssociative(const std::string& aOperator);

    // Applies a binary operator. Throws TCalculatorError on e.g. division by zero. Time: O(1)
    static double ApplyBinary(const std::string& aOperator, double aLeft, double aRight);

    // Applies a unary operator or function. Throws TCalculatorError on domain errors. Time: O(1)
    static double ApplyUnary(const std::string& aName, double aValue);

    // Comma-separated list of supported functions, for the help text.
    static std::string GetFunctionList();

    // Formats a number for display with up to 10 significant digits (12.5, 0.333333333). Time: O(1)
    static std::string FormatNumber(double aValue);
};
