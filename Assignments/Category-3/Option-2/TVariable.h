// TVariable.h
// A named variable stored in the symbol table.
#pragma once
#include <string>

// Heap-allocated data object. Owned by the AVL tree inside TSymbolTable.
class TVariable {
private:
    std::string name;
    double value;

public:
    TVariable(const std::string& aName, double aValue) : name(aName), value(aValue) {}

    const std::string& GetName() const { return name; }
    double GetValue() const { return value; }
    void SetValue(double aValue) { value = aValue; }
};
