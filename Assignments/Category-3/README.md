# Category 3 – Option 2: Interpreted Calculator

Option 2 is selected.

The program starts an interactive calculator. The user defines variables with `set` and evaluates infix expressions with `calc`. Run with `--demo` (or type `demo`) to see every feature.

## Commands
| Command | Example | What it does |
|---|---|---|
| `set <name> = <expression>` | `set x = 10` | Defines or updates a variable in the AVL symbol table |
| `calc <expression>` | `calc (x + 5) * 3^2 - (14 / 4) * y` | Parses the expression into a tree and evaluates it |
| `tree <expression>` | `tree -x^2 + ln(y)` | Draws the expression tree, prints the traversals and each evaluation step |
| `vars` | | Lists all variables alphabetically (in-order traversal) |
| `symtree` | | Draws the AVL tree with height and balance factor per node |
| `demo`, `help`, `exit` | | |

## Trees
| Tree | Used for | Key operations |
|---|---|---|
| AVL tree (symbol table) | Variables: name → `double` value | `Insert`, `Search`, `GetHeight`, `GetBalanceFactor`, LL/RR/LR/RL rotations |
| Binary expression tree | The parsed expression | Built by the parser, evaluated with a post-order traversal |

Supported: numbers, `+ - * / ^`, parentheses, unary minus and the functions `ln`, `log` and `exp` (plus `sqrt`, `sin`, `cos`, `tan` and `abs`). The constants `pi` and `e` are predefined, the last result is stored in `ans`, and implicit multiplication like `2x` and `3(x + 1)` works.

`^` is right-associative and binds tighter than unary minus, so `2^3^2 = 512` and `-2^2 = -4`.

The parser uses the shunting-yard algorithm with an operator stack and an operand stack, building the tree directly. Variables are looked up with the symbol table's `Search` while parsing, so the tree's leaves hold numbers or variable values.

Syntax and math errors (unmatched parentheses, undefined variables, division by zero) are reported with their position.

## Files
| File | Purpose |
|---|---|
| `app.cpp` | Starts the calculator (interactive or `--demo`) |
| `TCalculatorApp.h/.cpp` | Console UI (commands, input, printing) |
| `TAVLTree.h` | Template AVL tree with rotations and an in-order traversal callback |
| `TSymbolTable.h/.cpp` | Symbol table that wraps `TAVLTree<std::string, TVariable>` |
| `TVariable.h` | `TVariable` class (name and value) |
| `TToken.h` | `TToken` class and `ETokenType` enum |
| `TTokenizer.h/.cpp` | Splits the input string into a queue of tokens |
| `TExpressionParser.h/.cpp` | Shunting-yard parser that builds the expression tree |
| `TExpressionNode.h` | `TExpressionNode` class and `ENodeType` enum |
| `TExpressionTree.h/.cpp` | Owns the tree, evaluates it (post-order) and prints the traversals |
| `TMathOperations.h/.cpp` | Precedence, associativity and how each operator/function is calculated |
| `TCalculatorError.h` | Exception class for syntax and math errors |
| `TStack.h` / `TQueue.h` | Template linked-list stack and queue |

The stack and queue are adapted from Submission 4. The AVL tree takes ownership of every `TVariable*`, and each expression node owns its children, so all memory is freed by the destructors.