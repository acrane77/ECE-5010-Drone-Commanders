#include "common-tests.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"

// Interpreter specific run helper (moved from common-tests)
inline std::string eval(std::string source) {
    try {
        Lexer lex(source);
        std::vector<Token> tokens = lex.tokenize();
        Parser parser(source, tokens); 
        auto ast = parser.parse(); 

        if (!ast.has_value()) return "Parse Error"; 

        Interpreter interpreter(source);
        std::string finalOutput = "Success"; 

        for (size_t i = 0; i < ast->size(); ++i) {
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
    std::cout << "\n--- Running Interpreter Tests ---\n";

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
}

int main() {
    testInterpreter();
    printSummary();
    return 0;
}