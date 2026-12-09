// TCalculatorError.h
// Exception type for syntax and math errors in the calculator.
#pragma once
#include <stdexcept>
#include <string>

class TCalculatorError : public std::runtime_error {
public:
    explicit TCalculatorError(const std::string& aMessage) : std::runtime_error(aMessage) {}
};
