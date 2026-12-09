// app.cpp : Category 3, Option 2 (Advanced): Interpreted Calculator.

#include <string>
#include "app.h"
#include "TCalculatorApp.h"

int RunApp(int argc, char* argv[]) {
    TCalculatorApp calculator;

    if (argc > 1 && std::string(argv[1]) == "--demo") {
        calculator.RunDemo();
        return 0;
    }

    calculator.Run();
    return 0;
}
