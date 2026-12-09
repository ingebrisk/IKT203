// TSymbolTable.h
// Stores user-defined variables (name -> double value) in an AVL tree.
#pragma once
#include <string>
#include <iostream>
#include "TAVLTree.h"
#include "TVariable.h"

class TSymbolTable {
private:
    // Owns every TVariable object (see TAVLTree ownership notes).
    TAVLTree<std::string, TVariable> variables;

    // Callback for TAVLTree::TraverseInorder. aContext is the std::ostream to print to.
    static void PrintVariable(const std::string& aName, TVariable* aVariable, void* aContext);

public:
    TSymbolTable() = default;

    // Defines a new variable or updates an existing one. Calls the tree's Insert().
    // Time: O(log n)
    void Define(const std::string& aName, double aValue);

    // Looks up a variable using the tree's Search(). Returns false if it is not defined.
    // Time: O(log n)
    bool Lookup(const std::string& aName, double& aOutValue) const;

    // Prints all variables in alphabetical order (in-order traversal). Time: O(n)
    void PrintVariables(std::ostream& aOut) const;

    // Prints the AVL tree structure (heights and balance factors). Time: O(n)
    void PrintStructure(std::ostream& aOut) const;

    // Time: O(1)
    int GetCount() const;

    // A valid name starts with a letter or "_", followed by letters, digits or "_", and must not be a reserved function name (ln, log, exp, ...). Time: O(length)
    static bool IsValidName(const std::string& aName);
};
