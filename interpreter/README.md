# Interpreter Specific README

## Review Order
I recommend you review the files in the following order:

1. token.hpp - contains declaration of the token & tokentype structs used by the lexer.
2. lexer.hpp, lexer.cpp - Full declaration and definition of the lexer which turns raw sourcecode into tokens.
3. expr.hpp - Contains declarations for the primitive value type (CValue) along with different types of operations required for the language.
4. statement.hpp - Contains declarations and definitions for the different language features (like if statements, while, declarations, expressions, etc)
5. parser.hpp/parser.cpp - Full declaration and definition of the parser, which takes the tokens produced by the lexer along with the definitions in expr.hpp and statement.hpp to build the AST.
6. visitor.hpp - Contains the visitor pattern implementation for expr, statement, and CValue types used later in the interpreter.
7. memory.hpp/memory.cpp - virtual memory implementations, any CPointer struct points to the memory map in these files so users cannot write to real memory.
8. environment.hpp/environment.cpp - contains the environment which each function or variable lives in, this allows us to scope certain functions or variables.
9. callable.hpp/callable.cpp - Contains definition/declaration for function calls & structs
10. interpreter.hpp/interpreter.cpp - Contains full declaration and definition of the interpreter which takes the parser's constructed AST and runs over it, executing the code in C++ according to our languages rules.
11. native.hpp/native.cpp - Contains full declarations/definitions of C# implemented functions used for the game, such as mine(), scan(), etc
12. api.hpp/api.cpp - Contains the full declaration/definitions of our Foreign Function Interface which communicates with the C# game via dll.

Our test suite (used for test driven development) is also available under `./test-suite`