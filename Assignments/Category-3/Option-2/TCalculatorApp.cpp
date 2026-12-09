// TCalculatorApp.cpp
// Command handling for the interpreted calculator.
#include <iostream>
#include "TCalculatorApp.h"
#include "TMathOperations.h"
#include "TCalculatorError.h"
#include <cctype>
#include <cmath>

TCalculatorApp::TCalculatorApp(std::ostream& aOut) : out(aOut) {
    // Built-in constants (can be overwritten by the user)
    symbols.Define("pi", std::acos(-1.0));
    symbols.Define("e", std::exp(1.0));
}

std::string TCalculatorApp::Trim(const std::string& aText) {
    size_t start = 0;
    while (start < aText.size() && std::isspace(static_cast<unsigned char>(aText[start]))) start++;
    size_t end = aText.size();
    while (end > start && std::isspace(static_cast<unsigned char>(aText[end - 1]))) end--;
    return aText.substr(start, end - start);
}

void TCalculatorApp::PrintHelp() const {
    out << "------------------------------------------------------------------\n"
        << "Commands:\n"
        << "  set <name> = <expression>  Define a variable     (set x = 10, set y = x / 4)\n"
        << "  calc <expression>          Evaluate an expression (calc (x + 5) * 3^2 - (14 / 4) * y)\n"
        << "  tree <expression>          Show the expression tree, traversals and evaluation steps\n"
        << "  vars                       List all variables (in-order traversal of the AVL tree)\n"
        << "  symtree                    Show the AVL tree structure of the symbol table\n"
        << "  demo                       Run a demonstration of all features\n"
        << "  help                       Show this help\n"
        << "  exit                       Quit\n"
        << "Operators: + - * / ^ ( )   Functions: " << TMathOperations::GetFunctionList() << "\n"
        << "Constants: pi, e.  The last result is stored in 'ans'.  Implicit multiplication: 2x, 3(x+1)\n"
        << "------------------------------------------------------------------\n";
}

void TCalculatorApp::HandleSet(const std::string& aArgument) {
    size_t equalsPos = aArgument.find('=');
    if (equalsPos == std::string::npos) {
        out << "Usage: set <name> = <expression>\n";
        return;
    }

    std::string name = Trim(aArgument.substr(0, equalsPos));
    std::string valueText = Trim(aArgument.substr(equalsPos + 1));

    if (!TSymbolTable::IsValidName(name)) {
        out << "Error: '" << name << "' is not a valid variable name "
            << "(use letters, digits and '_', start with a letter, and avoid function names).\n";
        return;
    }
    if (valueText.empty()) {
        out << "Usage: set <name> = <expression>\n";
        return;
    }

    try {
        // The value may itself be an expression, e.g. "set y = 2 * x"
        expression.Build(valueText, symbols);
        double value = expression.Evaluate();
        symbols.Define(name, value); // -> AVL tree insert
        out << name << " = " << TMathOperations::FormatNumber(value) << std::endl;
    }
    catch (const TCalculatorError& error) {
        out << error.what() << std::endl;
    }
}

void TCalculatorApp::HandleCalc(const std::string& aArgument) {
    if (aArgument.empty()) {
        out << "Usage: calc <expression>\n";
        return;
    }
    try {
        expression.Build(aArgument, symbols); // Parse -> binary expression tree
        double result = expression.Evaluate(); // Post-order traversal
        symbols.Define("ans", result);
        out << "= " << TMathOperations::FormatNumber(result) << std::endl;
    }
    catch (const TCalculatorError& error) {
        out << error.what() << std::endl;
    }
}

void TCalculatorApp::HandleTree(const std::string& aArgument) {
    if (aArgument.empty()) {
        out << "Usage: tree <expression>\n";
        return;
    }
    try {
        expression.Build(aArgument, symbols);
        int nodeCount = expression.GetNodeCount();
        out << "Expression tree (" << nodeCount << (nodeCount == 1 ? " node" : " nodes") << ", height "
            << expression.GetHeight() << "):\n";
        expression.Print(out);
        out << "Pre-order  (prefix):  " << expression.ToPrefix() << std::endl
            << "In-order   (infix):   " << expression.ToInfix() << std::endl
            << "Post-order (postfix): " << expression.ToPostfix() << std::endl
            << "Evaluation steps (post-order):\n";
        double result = expression.Evaluate(&out);
        symbols.Define("ans", result);
        out << "= " << TMathOperations::FormatNumber(result) << std::endl;
    }
    catch (const TCalculatorError& error) {
        out << error.what() << std::endl;
    }
}

bool TCalculatorApp::ExecuteCommand(const std::string& aLine) {
    std::string line = Trim(aLine);
    if (line.empty()) return true;

    // Split into command word and argument
    size_t split = 0;
    while (split < line.size() && !std::isspace(static_cast<unsigned char>(line[split]))) split++;
    std::string command = line.substr(0, split);
    std::string argument = Trim(line.substr(split));

    if (command == "set") HandleSet(argument);
    else if (command == "calc") HandleCalc(argument);
    else if (command == "tree") HandleTree(argument);
    else if (command == "vars") symbols.PrintVariables(out);
    else if (command == "symtree") symbols.PrintStructure(out);
    else if (command == "demo") RunDemo();
    else if (command == "help") PrintHelp();
    else if (command == "exit" || command == "quit") return false;
    else out << "Unknown command '" << command << "'. Type 'help' to see all commands.\n";

    return true;
}

void TCalculatorApp::Run() {
    out << "\n Interpreted Calculator (AVL symbol table + binary expression tree) \n";
    PrintHelp();

    std::string line;
    while (true) {
        out << ">> " << std::flush;
        if (!std::getline(std::cin, line)) break; // End of input
        if (!ExecuteCommand(line)) break;
    }
    out << "Goodbye!\n";
}

void TCalculatorApp::RunDemo() {
    const char* const script[] = {
        // Variables go into the AVL symbol table
        "set x = 10",
        "set y = 2.5",
        // The example from the assignment text
        "calc (x + 5) * 3^2 - (14 / 4) * y",
        "tree (x + 5) * 3^2 - (14 / 4) * y",
        // Functions, precedence and associativity
        "calc ln(e) + log(1000) + exp(0)",
        "calc -2^2",
        "calc 2^3^2",
        "calc 8 - 3 - 2",
        "calc 2x + 3(y - 1)",
        "set area = pi * (x / 2)^2",
        "calc ans / 2",
        // Several inserts in sorted order force AVL rotations
        "set a = 1", "set b = 2", "set c = 3", "set d = 4", "set f = 5", "set g = 6",
        "vars",
        "symtree",
        // Error handling
        "calc 10 / (x - 10)",
        "calc ln(0)",
        "calc (1 + 2",
        "calc 1 + 2)",
        "calc 5 * / 3",
        "calc ln 5",
        "set 2x = 4",
        "calc w + 1",
        "calc 4 $ 2",
    };

    out << "\n================ DEMO ================\n";
    for (const char* command : script) {
        out << "\n>> " << command << std::endl;
        ExecuteCommand(command);
    }
    out << "\n============== END DEMO ==============\n";
}
