#include "common-tests.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"

// Interpreter specific evaluate helper 
std::string eval(std::string source) {
    try {
        Lexer lex(source);
        std::vector<Token> tokens = lex.tokenize();
        Parser parser(source, tokens); 
        auto ast = parser.parse(); 

        if (!ast.has_value()) return "Parse Error"; 

        Interpreter interpreter(source);
        std::string finalOutput = "Success"; 

        for (size_t i = 0; i < ast->size(); i++) {
            const auto& stmt = (*ast)[i];
            if (i == ast->size() - 1) {
                if (auto exprStmt = dynamic_cast<Expression*>(stmt.get())) {
                    CValue result = interpreter.evaluate(exprStmt->expr);
                    finalOutput = stringify(result);
                    continue; 
                }
            }
            interpreter.execute(*stmt);
        }
        
        return finalOutput;
    } 
    catch (const std::runtime_error& e) {
        return std::string(e.what());
    }
    catch (const std::exception& e) {
        return "Error: " + std::string(e.what());
    }
}

void testInterpreter() {
    // Test 1: Integer Arithmetic
    {
        assertEqual(eval("1 + 2;"), "3", "Int Add");
        assertEqual(eval("10 - 4;"), "6", "Int Subtract");
        assertEqual(eval("3 * 4;"), "12", "Int Multiply");
        assertEqual(eval("10 / 2;"), "5", "Int Divide");
        assertEqual(eval("10 / 4;"), "2", "Int Truncation (C-Style)");
        assertEqual(eval("(-5) * 2;"), "-10", "Int Unary Minus");
        assertEqual(eval("10 % 3;"), "1", "Int Modulo");
    }

    // Test 2: Float Arithmetic
    {
        assertEqual(eval("1.5 + 2.5;"), "4", "Float Add"); 
        assertEqual(eval("10.0 / 4.0;"), "2.5", "Float Divide");
        assertEqual(eval("10 / 4.0;"), "2.5", "Mixed Divide (Int / Float)");
        assertEqual(eval("10.0 / 4;"), "2.5", "Mixed Divide (Float / Int)");
        assertEqual(eval("-1.5;"), "-1.5", "Float Unary Minus");
    }

    // Test 3: Precedence & Grouping
    {
        assertEqual(eval("1 + 2 * 3;"), "7", "Precedence (* before +)");
        assertEqual(eval("(1 + 2) * 3;"), "9", "Grouping (Parens)");
        assertEqual(eval("2 * 3 + 4 * 5;"), "26", "Complex Precedence");
    }

    // Test 4: Logic & Comparison
    {
        assertEqual(eval("1 < 2;"), "true", "Less Than");
        assertEqual(eval("1 >= 2;"), "false", "Greater Equal");
        assertEqual(eval("1 == 1;"), "true", "Equality");
        assertEqual(eval("1 != 2;"), "true", "Inequality");
        assertEqual(eval("!true;"), "false", "Logical NOT");
        assertEqual(eval("!false;"), "true", "Logical NOT");
        assertEqual(eval("!(1 < 2);"), "false", "Grouped Logic");
    }

    // Test 5: Runtime Errors
    {
        assertEqual(eval("1 / 0;"), "Division by zero", "Error: Div by Zero");
        assertEqual(eval("10 % 0;"), "Modulation by zero.", "Error: Mod by Zero");
        assertEqual(eval("10.5 % 2;"), "Operands for modulo must be integers.", "Error: Float Modulo");
        assertEqual(eval("true + 1;"), "Operands must be numbers", "Error: Invalid Types");
    }
    
    // Test 6: Statements and State
    {
        assertEqual(eval("int a = 5; a;"), "5", "Variable Declaration");
        assertEqual(eval("int a = 5; a = a + 5; a;"), "10", "Variable Assignment");
        assertEqual(eval("int a = 5; { int a = 10; } a;"), "5", "Block Scoping");
    }

    // Test 7: Logical Operators & Short-Circuiting
    {
        assertEqual(eval("true && false;"), "false", "Logical AND");
        assertEqual(eval("false || true;"), "true", "Logical OR");
        assertEqual(eval("false && (1 / 0 == 1);"), "false", "Short-Circuit AND");
        assertEqual(eval("true || (1 / 0 == 1);"), "true", "Short-Circuit OR");
    }

    // Test 8: Ternary Operator
    {
        assertEqual(eval("true ? 10 : 20;"), "10", "Ternary True");
        assertEqual(eval("false ? 10 : 20;"), "20", "Ternary False");
        assertEqual(eval("int x = 5; x > 3 ? x * 2 : x / 2;"), "10", "Ternary Expression");
    }

    // Test 9: If / Else Branching
    {
        assertEqual(eval("int x = 0; if (true) { x = 1; } x;"), "1", "If Statement (True)");
        assertEqual(eval("int x = 0; if (false) { x = 1; } x;"), "0", "If Statement (False)");
        assertEqual(eval("int x = 0; if (false) { x = 1; } else { x = 2; } x;"), "2", "If/Else Statement");
    }

    // Test 10: While Loops
    {
        assertEqual(eval("int x = 0; while (x < 5) { x++; } x;"), "5", "While Loop");
        assertEqual(eval("int x = 1; while (false) { x = 10; } x;"), "1", "While Loop (Never executes)");
    }

    // Test 11: Break and Continue
    {
        assertEqual(eval("int x = 0; while (x < 5) { if (x == 3) { break; } x++; } x;"), "3", "Loop Break");
        assertEqual(eval("int sum = 0; int x = 0; while (x < 3) { x++; if (x == 2) { continue; } sum += x; } sum;"), "4", "Loop Continue");
    }

    // Test 12: For Loops
    {
        assertEqual(eval("int sum = 0; for (int i = 1; i <= 3; i++) { sum += i; } sum;"), "6", "For Loop Execution");
        assertEqual(eval("for (int i = 0; i < 3; i++) {} i;"), "Undefined variable 'i'.", "For Loop Variable Scope");
        assertEqual(eval("int sum = 0; for (int i = 1; i <= 3; i++) { if (i == 2) { continue; } sum += i; } sum;"), "4", "For Loop Continue");
    }

    // Test 13: Array Declarations & Initialization
    {
        assertEqual(eval("int arr[3] = {10, 20, 30}; arr[0];"), "10", "Array Get: First Element");
        assertEqual(eval("int arr[3] = {10, 20, 30}; arr[2];"), "30", "Array Get: Last Element");
        assertEqual(eval("int arr[3] = {10, 20, 30}; int i = 1; arr[i + 1];"), "30", "Array Get: Expression as Index");
        assertEqual(eval("int arr[3]; arr[0] = 5; arr[0];"), "5", "Array Set: Basic Assignment");
    }

    // Test 14: Array Compound Assignment (Desugaring Execution)
    {
        assertEqual(eval("int arr[2] = {5, 10}; arr[1] += 5; arr[1];"), "15", "Array Set: Compound (+=)");
        assertEqual(eval("int arr[2] = {5, 10}; arr[0] *= 2; arr[0];"), "10", "Array Set: Compound (*=)");
    }

    // Test 15: Array Bounds Checking (Runtime Errors)
    {
        assertEqual(eval("int arr[2] = {1, 2}; arr[2];"), "Array index out of bounds.", "Error: Array Get Out of Bounds (Over)");
        assertEqual(eval("int arr[2] = {1, 2}; arr[-1];"), "Array index out of bounds.", "Error: Array Get Out of Bounds (Under)");
        assertEqual(eval("int arr[2] = {1, 2}; arr[2] = 5;"), "Array index out of bounds.", "Error: Array Set Out of Bounds");
        assertEqual(eval("int arr[-1];"), "Array size must be positive.", "Error: Negative Array Size");
    }

    // Test 16: Sizeof Operator
    {
        assertEqual(eval("int arr[5]; sizeof arr;"), "5", "Sizeof: Array");
        assertEqual(eval("int arr[3] = {1, 2, 3}; sizeof(arr);"), "3", "Sizeof: Array with Parens");
        assertEqual(eval("sizeof \"hello\";"), "5", "Sizeof: String");
        assertEqual(eval("sizeof 100;"), "1", "Sizeof: Integer");
    }

    // Test 17: Basic Function Calls & Returns
    {
        assertEqual(eval("int add(int a, int b) { return a + b; } add(5, 7);"), "12", "Functions: Basic Call");
        assertEqual(eval("int getAnswer() { return 42; } getAnswer();"), "42", "Functions: No Parameters");
        assertEqual(eval("int test(int x) { if (x == 0) return 100; return 200; } test(0);"), "100", "Functions: Early Return");
        assertEqual(eval("int test(int x) { if (x == 0) return 100; return 200; } test(1);"), "200", "Functions: Late Return");
    }

    // Test 18: Recursion
    {
        assertEqual(eval("int factorial(int n) { if (n <= 1) return 1; return n * factorial(n - 1); } factorial(5);"), "120", "Functions: Recursion (Factorial)");
        assertEqual(eval("int fib(int n) { if (n <= 1) return n; return fib(n - 2) + fib(n - 1); } fib(6);"), "8", "Functions: Recursion (Fibonacci)");
    }

    // Test 19: Standard C Functionality
    {
        assertEqual(eval("int square(int x) { return x * x; } square(3) + square(4);"), "25", "Functions: In Binary Expressions");
        assertEqual(eval("int doubleIt(int x) { return x * 2; } doubleIt(doubleIt(doubleIt(2)));"), "16", "Functions: Call as Argument");
        assertEqual(eval("int arr[3] = {1, 2, 3}; void mutate() { arr[0] = 99; return; } mutate(); arr[0];"), "99", "Functions: Global Array Mutation");
    }

    // Test 20: Lexical Scoping / Shadowing
    {
        assertEqual(eval("int x = 10; int getX() { return x; } int main() { int x = 20; return getX(); } main();"), "10", "Functions: Lexical Scoping");
    }

    // Test 21: Error Handling 
    {
        assertEqual(eval("int add(int a, int b) { return a + b; } add(1);"), "Expected 2 arguments but got 1.", "Functions: Arity Mismatch (Under)");
        assertEqual(eval("int add(int a, int b) { return a + b; } add(1, 2, 3);"), "Expected 2 arguments but got 3.", "Functions: Arity Mismatch (Over)");
        assertEqual(eval("int x = 5; x();"), "Only functions are callable.", "Functions: Calling a non-function");

    }

    // Test 22: Struct Declarations and Initialization
    {
        assertEqual(eval("struct Point { int x; int y; }; Point p = Point(10, 20); p.x;"), "10", "Structs: Property Get (First Field)");
        assertEqual(eval("struct Point { int x; int y; }; Point p = Point(10, 20); p.y;"), "20", "Structs: Property Get (Second Field)");
    }

    // Test 23: Struct Property Assignment
    {
        assertEqual(eval("struct Player { int hp; }; Player p = Player(100); p.hp = 50; p.hp;"), "50", "Structs: Property Set");
        assertEqual(eval("struct Player { int hp; }; Player p = Player(100); p.hp += 25; p.hp;"), "125", "Structs: Compound Property Set (+=)");
        assertEqual(eval("struct Node { int val; }; Node a = Node(1); Node b = Node(2); a.val = b.val = 99; a.val;"), "99", "Structs: Chained Property Set");
    }

    // Test 24: Structs and Functions
    {
        assertEqual(eval("struct Vec { int x; int y; }; int getArea(Vec v) { return v.x * v.y; } getArea(Vec(5, 4));"), "20", "Structs: Passed as Function Argument");
        assertEqual(eval("struct Box { int size; }; Box makeBox(int s) { return Box(s); } makeBox(42).size;"), "42", "Structs: Returned from Function and Chained");
    }

    // Test 25: Struct Error Handling
    {
        assertEqual(eval("struct Point { int x; }; Point p = Point(1, 2);"), "Expected 1 arguments but got 2.", "Structs: Error on Arity Mismatch");
        assertEqual(eval("struct Point { int x; }; Point p = Point(1); p.z;"), "Undefined property 'z' on struct instance.", "Structs: Error on Undefined Property Get");
        assertEqual(eval("struct Point { int x; }; Point p = Point(1); p.z = 5;"), "Undefined property 'z' on struct instance.", "Structs: Error on Undefined Property Set"); // Assuming 'set' also checks bounds, if it dynamically adds fields, this test will fail (which is valid for dynamically typed languages, but usually not C-style!)
        assertEqual(eval("int x = 5; x.y;"), "Only struct instances have properties.", "Structs: Error Get on Primitive");
        assertEqual(eval("int x = 5; x.y = 10;"), "Only struct instances have fields.", "Structs: Error Set on Primitive");
    }

    // Test 26: Pointers and Memory
    {
        assertEqual(eval("int a = 5; int p = &a; *p;"), "5", "Pointers: Read Dereference");
        assertEqual(eval("int a = 5; int p = &a; *p = 10; a;"), "10", "Pointers: Write Dereference");
        assertEqual(eval("int a = 5; int p = &a; *p += 15; a;"), "20", "Pointers: Compound Assignment");
        assertEqual(eval("int a = 5; int p = &a; int q = p; *q = 99; a;"), "99", "Pointers: Pointer Copying");
    }

    // Test 27: Pointer Errors
    {
        assertEqual(eval("int a = 5; *a = 10;"), "Invalid assignment target: cannot dereference a non-pointer.", "Pointers: Dereference assignment non-pointer error");
        assertEqual(eval("int a = 5; *a;"), "Cannot dereference a non-pointer.", "Pointers: Error on deref non-pointer read");
        assertEqual(eval("&5;"), "Can only take the address of a variable.", "Pointers: Address of literal error");
    }

    // Test 28: Type Casting 
    {
        assertEqual(eval("int a = 5; float y = (float)a; y;"), "5", "Type Casting: Int to Float");
        assertEqual(eval("float f = 3.14; int i = (int)f; i;"), "3", "Type Casting: Float to Int");
        assertEqual(eval("int p = (int*)4096; (int)p;"), "4096", "Type Casting: Pointer to Int");
        assertEqual(eval("int a = 42; int rawAddress = (int)&a; int ptr = (int*)rawAddress; *ptr;"), "42", "Type Casting: Int to Pointer Dereference");
        assertEqual(eval("int a = 10; int ptr = (int*)(int)&a; *ptr = 99; a;"), "99", "Type Casting: Memory Write via Casted Pointer");
    }
}

int main() {
    testInterpreter();
    printSummary();
    return 0;
}