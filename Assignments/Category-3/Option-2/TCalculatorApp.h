// TCalculatorApp.h
// Console user interface for the interpreted calculator.
// Only handles input/output. All parsing and evaluation lives in the tree classes (SoC).
#pragma once
#include <string>
#include <iostream>
#include "TSymbolTable.h"
#include "TExpressionTree.h"

class TCalculatorApp {
private:
    TSymbolTable symbols;       // Variables (AVL tree)
    TExpressionTree expression; // Last parsed expression (binary expression tree)
    std::ostream& out;

    // Command handlers. Each catches its own TCalculatorError and prints it.
    void HandleSet(const std::string& aArgument);
    void HandleCalc(const std::string& aArgument);
    void HandleTree(const std::string& aArgument);
    void PrintHelp() const;

    static std::string Trim(const std::string& aText);

public:
    explicit TCalculatorApp(std::ostream& aOut = std::cout);

    // Executes one command line. Returns false when the user wants to quit.
    bool ExecuteCommand(const std::string& aLine);

    // Interactive read-eval-print loop on std::cin.
    void Run();

    // Runs a scripted demonstration of every feature.
    void RunDemo();
};
