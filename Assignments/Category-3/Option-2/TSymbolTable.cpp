// TSymbolTable.cpp
// Implementation of the AVL-backed symbol table.
#include "TSymbolTable.h"
#include "TMathOperations.h"
#include <cctype>

void TSymbolTable::PrintVariable(const std::string& aName, TVariable* aVariable, void* aContext) {
    std::ostream* out = static_cast<std::ostream*>(aContext);
    *out << "  " << aName << " = " << TMathOperations::FormatNumber(aVariable->GetValue()) << "\n";
}

void TSymbolTable::Define(const std::string& aName, double aValue) {
    TVariable* existing = variables.Search(aName);
    if (existing != nullptr) {
        // Update in place, no need to allocate a new object
        existing->SetValue(aValue);
        return;
    }
    // New variable. Allocated on the heap, ownership is handed to the tree
    variables.Insert(aName, new TVariable(aName, aValue));
}

bool TSymbolTable::Lookup(const std::string& aName, double& aOutValue) const {
    const TVariable* variable = variables.Search(aName);
    if (variable == nullptr) return false;
    aOutValue = variable->GetValue();
    return true;
}

void TSymbolTable::PrintVariables(std::ostream& aOut) const {
    if (variables.GetCount() == 0) {
        aOut << "  (no variables defined)\n";
        return;
    }
    variables.TraverseInorder(&TSymbolTable::PrintVariable, &aOut);
}

void TSymbolTable::PrintStructure(std::ostream& aOut) const {
    aOut << "AVL symbol table: " << variables.GetCount() << " variable(s), height "
         << variables.GetTreeHeight() << "\n";
    variables.PrintStructure(aOut);
}

int TSymbolTable::GetCount() const {
    return variables.GetCount();
}

bool TSymbolTable::IsValidName(const std::string& aName) {
    if (aName.empty()) return false;
    unsigned char first = static_cast<unsigned char>(aName[0]);
    if (!std::isalpha(first) && first != '_') return false;
    for (char c : aName) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!std::isalnum(uc) && uc != '_') return false;
    }
    return !TMathOperations::IsFunction(aName);
}
