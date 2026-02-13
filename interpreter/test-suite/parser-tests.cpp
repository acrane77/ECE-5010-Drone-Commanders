#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "parser.hpp"
#include "lexer.hpp"
#include "ast-visitor.hpp"
#include "common-tests.hpp"

// 1. Local stringifier (translates AST nodes to easy-to-read strings)
struct StmtStringifier : public StatementVisitor {
    AstPrinter exprPrinter;
    std::string_view source;
    std::string result;

    StmtStringifier(std::string_view src) : exprPrinter(src), source(src) {}

    void visit(Expression& stmt) override {
        result = std::visit(exprPrinter, stmt.expr);
    }

    void visit(Declaration& stmt) override {
        std::string typeStr(source.substr(stmt.typeToken.start, stmt.typeToken.length));
        std::string nameStr(source.substr(stmt.variableToken.start, stmt.variableToken.length));
        std::string initStr = stmt.init.has_value() ? std::visit(exprPrinter, stmt.init.value()) : "nil";
        
        result = "(decl " + typeStr + " " + nameStr + " " + initStr + ")";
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
};

// 2. Parser specific run helper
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

// 3. The Tests
void testParser() {
    std::cout << "\n--- Running Parser Tests ---\n";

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
}

int main() {
    testParser();
    printSummary();
    return 0;
}