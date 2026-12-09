// TMathOperations.cpp
// Implementation of operator rules and math functions.
#include "TMathOperations.h"
#include "TCalculatorError.h"
#include <cmath>
#include <sstream>

const std::string TMathOperations::UnaryMinus = "neg";

namespace {
    // Table of supported functions (kept in one place so it is easy to extend).
    const char* const FunctionNames[] = { "ln", "log", "exp", "sqrt", "sin", "cos", "tan", "abs" };
}

bool TMathOperations::IsBinaryOperator(const std::string& aSymbol) {
    return aSymbol == "+" || aSymbol == "-" || aSymbol == "*" || aSymbol == "/" || aSymbol == "^";
}

bool TMathOperations::IsFunction(const std::string& aName) {
    for (const char* name : FunctionNames) {
        if (aName == name) return true;
    }
    return false;
}

int TMathOperations::GetPrecedence(const std::string& aOperator) {
    if (aOperator == "+" || aOperator == "-") return 1;
    if (aOperator == "*" || aOperator == "/") return 2;
    if (aOperator == UnaryMinus) return 3;
    if (aOperator == "^") return 4;
    return 0;
}

bool TMathOperations::IsRightAssociative(const std::string& aOperator) {
    return aOperator == "^" || aOperator == UnaryMinus;
}

double TMathOperations::ApplyBinary(const std::string& aOperator, double aLeft, double aRight) {
    if (aOperator == "+") return aLeft + aRight;
    if (aOperator == "-") return aLeft - aRight;
    if (aOperator == "*") return aLeft * aRight;
    if (aOperator == "/") {
        if (aRight == 0.0) throw TCalculatorError("Math error: division by zero");
        return aLeft / aRight;
    }
    if (aOperator == "^") {
        double result = std::pow(aLeft, aRight);
        if (std::isnan(result)) {
            throw TCalculatorError("Math error: negative base with a non-integer exponent");
        }
        return result;
    }
    throw TCalculatorError("Internal error: unknown operator '" + aOperator + "'");
}

double TMathOperations::ApplyUnary(const std::string& aName, double aValue) {
    if (aName == UnaryMinus) return -aValue;
    if (aName == "ln" || aName == "log") {
        if (aValue <= 0.0) throw TCalculatorError("Math error: " + aName + "() requires a positive argument");
        return aName == "ln" ? std::log(aValue) : std::log10(aValue);
    }
    if (aName == "exp") return std::exp(aValue);
    if (aName == "sqrt") {
        if (aValue < 0.0) throw TCalculatorError("Math error: sqrt() of a negative number");
        return std::sqrt(aValue);
    }
    if (aName == "sin") return std::sin(aValue);
    if (aName == "cos") return std::cos(aValue);
    if (aName == "tan") return std::tan(aValue);
    if (aName == "abs") return std::fabs(aValue);
    throw TCalculatorError("Internal error: unknown function '" + aName + "'");
}

std::string TMathOperations::GetFunctionList() {
    std::string list;
    for (const char* name : FunctionNames) {
        if (!list.empty()) list += ", ";
        list += name;
    }
    return list;
}

std::string TMathOperations::FormatNumber(double aValue) {
    if (aValue == 0.0) aValue = 0.0; // Turn -0 into 0
    std::ostringstream stream;
    stream.precision(10);
    stream << aValue;
    return stream.str();
}
