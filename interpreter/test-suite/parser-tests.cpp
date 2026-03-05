#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "parser.hpp"
#include "lexer.hpp"
#include "ast-visitor.hpp"
#include "common-tests.hpp"

// Local stringifier (translates AST nodes to strings)
struct StmtStringifier : public StatementVisitor {
    AstPrinter exprPrinter;
    std::string_view source;
    std::string result;

    StmtStringifier(std::string_view src) : exprPrinter(src), source(src) {}

    // Must implement visit() functions for all valid Expr
    void visit(Expression& stmt) override {
        result = std::visit(exprPrinter, stmt.expr);
    }

    void visit(Declaration& stmt) override {
        std::string typeStr(source.substr(stmt.typeToken.start, stmt.typeToken.length));
        std::string nameStr(source.substr(stmt.variableToken.start, stmt.variableToken.length));
        std::string initStr = stmt.init.has_value() ? std::visit(exprPrinter, stmt.init.value()) : "nil";
        
        // format (decl-array type name[size] init)
        if (stmt.isArray) {
            std::string sizeStr = stmt.arraySize.has_value() ? std::visit(exprPrinter, stmt.arraySize.value()) : "nil";
            result = "(decl-array " + typeStr + " " + nameStr + "[" + sizeStr + "] " + initStr + ")";
        } else {
            // Standard variable
            result = "(decl " + typeStr + " " + nameStr + " " + initStr + ")";
        }
    }

    void visit(Block& stmt) override {
        std::string blockStr = "(block";
        for (auto& s : stmt.statements) {
            StmtStringifier inner(source);
            s->accept(inner);
            blockStr += " " + inner.result;
        }
        blockStr += ")";
        result = blockStr;
    }
    
    void visit(If& stmt) override {
        std::string cond = std::visit(exprPrinter, stmt.condition);

        StmtStringifier thenString(source);
        stmt.thenBranch->accept(thenString);

        result = "(if " + cond + " " + thenString.result;

        if (stmt.elseBranch != nullptr) {
            StmtStringifier elseString(source);
            stmt.elseBranch->accept(elseString);
            result += " " + elseString.result;
        }

        result += ")";
    }

    void visit(While& stmt) override {
        std::string cond = std::visit(exprPrinter, stmt.condition);

        StmtStringifier bodyBlock(source);
        stmt.body->accept(bodyBlock);

        result = "(while " + cond + " " + bodyBlock.result;

        if (stmt.increment != nullptr) {
            StmtStringifier incrementStmt(source);
            stmt.increment->accept(incrementStmt);
            result += " " + incrementStmt.result;
        }

        result += ")";
    }

    void visit(Break& stmt) override {
        result = "(break)";
    }

    void visit(Continue& stmt) override {
        result = "(continue)";
    }

    void visit(Function& stmt) override {
        std::string name(source.substr(stmt.name.start, stmt.name.length));
        std::string type(source.substr(stmt.type.start, stmt.type.length));

        std::string param = "(";
        for (size_t i = 0; i < stmt.params.size(); i++) {
            std::string ptype(source.substr(stmt.params[i].type.start, stmt.params[i].type.length));
            std::string pname(source.substr(stmt.params[i].name.start, stmt.params[i].name.length));
            param += ptype + " " + pname;
            if (i < stmt.params.size() - 1) param += ", ";
        }
        param += ")";

        std::string body = "(block";
        for (auto& s:stmt.body) {
            StmtStringifier inner(source);
            s->accept(inner);
            body += " " + inner.result;
        }
        body += ")";

        result = "(func " + type + " " + name + " " + param + " " + body + ")";
    }

    void visit(Return& stmt) override {
        if (stmt.value.has_value()) {
            std::string val = std::visit(exprPrinter, stmt.value.value());
            result = "(return " + val + ")";
        }
        else {
            result = "(return)";
        }
    }

    void visit(Struct& stmt) override {
        std::string name(source.substr(stmt.name.start, stmt.name.length));
        std::string values = "";

        for (auto& value : stmt.data) {
            StmtStringifier inner(source);
            value->accept(inner);
            values += " " + inner.result;
        }

        result = "(struct " + name + values + ")";
    }

    void visit(Reference& stmt) override {
        std::string ptrStr = std::visit(exprPrinter, stmt.pointer);
        std::string valStr = std::visit(exprPrinter, stmt.value);
        
        result = "(deref-assign " + ptrStr + " " + valStr + ")";
    }
};

// Parser specific run helper
std::string parseToString(std::string source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(source, std::move(tokens));
    
    auto ast = parser.parse(); 
    if (!ast.has_value()) return "PARSE_ERROR";

    std::string finalOutput = "";
    for (size_t i = 0; i < ast->size(); ++i) {
        StmtStringifier stringifier(source);
        (*ast)[i]->accept(stringifier);
        finalOutput += stringifier.result;
        if (i < ast->size() - 1) finalOutput += " ";
    }
    return finalOutput;
}

// The Tests
void testParser() {
    // Test 1: Basic Math
    {
        assertEqual(parseToString("1 + 2;"), std::string("(+ 1 2)"), "Parser: Basic Addition");
    }

    // Test 2: Precedence
    {
        assertEqual(parseToString("1 + 2 * 3;"), std::string("(+ 1 (* 2 3))"), "Parser: Precedence (* over +)");
        assertEqual(parseToString("1 * 2 + 3;"), std::string("(+ (* 1 2) 3)"), "Parser: Precedence (* first)");
    }

    // Test 3: Grouping
    {
        assertEqual(parseToString("(1 + 2) * 3;"), std::string("(* (group (+ 1 2)) 3)"), "Parser: Grouping");
    }

    // Test 4: Unary Prefix
    {
        assertEqual(parseToString("-1;"), std::string("(- 1)"), "Parser: Unary Minus");
        assertEqual(parseToString("!true;"), std::string("(! true)"), "Parser: Logical Not");
    }

    // Test 5: Postfix 
    {
        assertEqual(parseToString("-a++;"), std::string("(- (postfix ++ a))"), "Parser: Postfix Increment");
    }

    // Test 6: Assignment & Desugaring
    {
        assertEqual(parseToString("a = 1;"), std::string("(assign a 1)"), "Parser: Assignment");
        assertEqual(parseToString("a += 10;"), std::string("(assign a (+ a 10))"), "Parser: Desugar +=");
        assertEqual(parseToString("x *= 2;"), std::string("(assign x (* x 2))"), "Parser: Desugar *=");
    }

    // Test 7: Comparison logic
    {
        assertEqual(parseToString("1 > 2 == false;"), std::string("(== (> 1 2) false)"), "Parser: Equality vs Comparison");
    }

    // Test 8: Variable Declarations
    {
        assertEqual(parseToString("int x = 5;"), std::string("(decl int x 5)"), "Parser: Declaration with init");
        assertEqual(parseToString("float y;"), std::string("(decl float y nil)"), "Parser: Declaration without init");
    }

    // Test 9: Blocks and Multiple Statements
    {
        assertEqual(parseToString("{ int a = 1; a = 2; }"), std::string("(block (decl int a 1) (assign a 2))"), "Parser: Block parsing");
        assertEqual(parseToString("x = 1; y = 2;"), std::string("(assign x 1) (assign y 2)"), "Parser: Multiple statements");
    }

    // Test 10: If and Else
    {
        assertEqual(parseToString("if (x > 5) { y = 1; } else { y = 2; }"), std::string("(if (> x 5) (block (assign y 1)) (block (assign y 2)))"), "Parser: If/Else Statement");
    }

    // Test 11: Logical and Ternary Operators
    {
        assertEqual(parseToString("true && false || true;"), std::string("(|| (&& true false) true)"), "Parser: Logical Operators");
        assertEqual(parseToString("x ? 1 : 2;"), std::string("(? x 1 2)"), "Parser: Ternary Operator");
    }

    // Test 12: While loops with Break and Continue
    {
        assertEqual(parseToString("while (i < 10) { break; continue; }"), std::string("(while (< i 10) (block (break) (continue)))"), "Parser: While Loop with Break/Continue");
    }

    // Test 13: Standard For-Loop desugaring to While loop
    {
        assertEqual(parseToString("for (int i = 0; i < 10; i++) { x = 1; }"), std::string("(block (decl int i 0) (while (< i 10) (block (assign x 1)) (postfix ++ i)))"), "Parser: For-Loop Desugaring");
    }

    // Test 14: Logical Precedence (&& should bind tighter than ||)
    {
        assertEqual(parseToString("true || false && true;"), std::string("(|| true (&& false true))"), "Parser: Logical AND over OR Precedence");
    }

    // Test 15: Ternary Precedence & Right-Associativity
    {
        assertEqual(parseToString("true || false ? 1 : 0;"), std::string("(? (|| true false) 1 0)"), "Parser: Ternary below Logical Precedence");
        assertEqual(parseToString("a ? 1 : b ? 2 : 3;"), std::string("(? a 1 (? b 2 3))"), "Parser: Chained Ternary (Right-Associative)");
    }

    // Test 16: Nested Control Flow
    {
        assertEqual(parseToString("if (x) { if (y) { a = 1; } else { a = 2; } }"), std::string("(if x (block (if y (block (assign a 1)) (block (assign a 2)))))"), "Parser: Nested If/Else Blocks");
    }

    // Test 17: Infinite For-Loop
    {
        assertEqual(parseToString("for (;;) { break; }"), std::string("(while true (block (break)))"), "Parser: For-Loop Desugaring (Empty Clauses)");
    }

    // Test 18: For-Loop Edge Cases (Missing Init & Increment)
    {
        assertEqual(parseToString("for (; i < 5;) { i++; }"), std::string("(while (< i 5) (block (postfix ++ i)))"), "Parser: For-Loop Desugaring (Condition Only)");
    }

    // Test 19: Array Declarations
    {
        assertEqual(parseToString("int arr[5];"), std::string("(decl-array int arr[5] nil)"), "Parser: Array Declaration (Size Only)");
        assertEqual(parseToString("int arr[] = {1, 2};"), std::string("(decl-array int arr[nil] {1, 2})"), "Parser: Array Declaration (Init Only)");
        assertEqual(parseToString("int arr[3] = {1, 2, 3};"), std::string("(decl-array int arr[3] {1, 2, 3})"), "Parser: Array Declaration (Size and Init)");
        assertEqual(parseToString("int arr[x * 2];"), std::string("(decl-array int arr[(* x 2)] nil)"), "Parser: Array Declaration (Expression as Size)");
    }

    // Test 20: Array Index Get & Set
    {
        assertEqual(parseToString("arr[0];"), std::string("arr[0]"), "Parser: Array Get");
        assertEqual(parseToString("arr[1 + 1] = 5;"), std::string("arr[(+ 1 1)] = 5"), "Parser: Array Set");
        assertEqual(parseToString("arr[0] += 10;"), std::string("arr[0] = (+ arr[0] 10)"), "Parser: Array Set Desugaring (+=");
    }

    // Test 21: Arrays in Complex Expressions
    {
        assertEqual(parseToString("arr[0] + arr[1];"), std::string("(+ arr[0] arr[1])"), "Parser: Array Get in Binary Expression");
    }
    
    // Test 22: Multi-dimensional array get 
    {
        assertEqual(parseToString("matrix[0][1];"), std::string("matrix[0][1]"), "Parser: Multi-Dimensional Array Get");
    }

    // Test 23: Function Declarations
    {
        assertEqual(parseToString("void ping() {}"), "(func void ping () (block))", "Parser: Empty Function");
        assertEqual(parseToString("int add(int x, int y) { return x + y; }"), "(func int add (int x, int y) (block (return (+ x y))))", "Parser: Function with Params");
    }

    // Test 24: Return Statements
    {
        assertEqual(parseToString("return 42;"), "(return 42)", "Parser: Return Statement with Value");
        assertEqual(parseToString("return;"), "(return)", "Parser: Empty Return Statement");
    }

    // Test 25: Function Errors
    {
        // Nested functions (illegal in C)
        assertEqual(parseToString("int add(int x, int y) { int sub(int a, int b) { return a - b; } return x + y; }"), "PARSE_ERROR", "Parser: Nested Functions");
    }

    // Test 26: Struct Declarations and Access
    {
        assertEqual(parseToString("struct Point { int x; int y; };"), "(struct Point (decl int x nil) (decl int y nil))", "Parser: Struct Declaration");       
        assertEqual(parseToString("p.x = p.y + 1;"), "p.x = (+ p.y 1)", "Parser: Struct Property Get and Set");
    }

    // Test 27: Pointers and Memory
    {
        assertEqual(parseToString("&x;"), "(& x)", "Parser: Address-Of Operator");
        assertEqual(parseToString("*p;"), "(* p)", "Parser: Dereference Operator");
        assertEqual(parseToString("*p = 10;"), "(deref-assign p 10)", "Parser: Dereference Assignment");
        assertEqual(parseToString("*p += 5;"), "(deref-assign p (+ (* p) 5))", "Parser: Dereference Compound Assignment");
    }

    // Test 28: Type Casting
    {
        assertEqual(parseToString("(float)a;"), "(cast float a)", "Parser: Standard Cast");
        assertEqual(parseToString("(int*)4096;"), "(cast int* 4096)", "Parser: Pointer Cast");
        assertEqual(parseToString("(char*)p;"), "(cast char* p)", "Parser: Char Pointer Cast");
    }
    
}

int main() {
    testParser();
    printSummary();
    return 0;
}