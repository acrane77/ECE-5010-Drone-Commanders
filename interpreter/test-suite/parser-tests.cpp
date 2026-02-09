#include <iostream>
#include <optional>
#include "parser.hpp"
#include "lexer.hpp"
#include "ast-visitor.hpp"
#include "common-tests.hpp"

// Helper to Run Parser and return Stringified AST
std::string parseToString(std::string source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    Parser parser(source, std::move(tokens));
    
    std::optional<Expr> result = parser.parse();
    
    if (!result) return "PARSE_ERROR";

    AstPrinter printer{source};
    return std::visit(printer, *result);
}

void testParser() {
    std::cout << "\n--- Running Parser Tests ---\n";

    // Test 1: Basic Math
    assertEqual(parseToString("1 + 2"), std::string("(+ 1 2)"), "Parser: Basic Addition");

    // Test 2: Precedence (Multiplication before Addition)
    assertEqual(parseToString("1 + 2 * 3"), std::string("(+ 1 (* 2 3))"), "Parser: Precedence (* over +)");
    assertEqual(parseToString("1 * 2 + 3"), std::string("(+ (* 1 2) 3)"), "Parser: Precedence (* first)");

    // Test 3: Grouping
    assertEqual(parseToString("(1 + 2) * 3"), std::string("(* (group (+ 1 2)) 3)"), "Parser: Grouping");

    // Test 4: Unary Prefix
    assertEqual(parseToString("-1"), std::string("(- 1)"), "Parser: Unary Minus");
    assertEqual(parseToString("!true"), std::string("(! true)"), "Parser: Logical Not");

    // Test 5: Postfix (Higher precedence than Prefix)
    // -a++ should parse as -(a++) -> (- (postfix ++ a))
    assertEqual(parseToString("-a++"), std::string("(- (postfix ++ a))"), "Parser: Postfix Increment");

    // Test 6: Assignment
    assertEqual(parseToString("a = 1"), std::string("(assign a 1)"), "Parser: Assignment");

    // Test 7: Desugaring (The big one!)
    // a += 10  should become  a = a + 10
    // Printed as: (assign a (+ a 10))
    assertEqual(parseToString("a += 10"), std::string("(assign a (+ a 10))"), "Parser: Desugar +=");
    assertEqual(parseToString("x *= 2"), std::string("(assign x (* x 2))"), "Parser: Desugar *=");

    // Test 8: Comparison logic
    assertEqual(parseToString("1 > 2 == false"), std::string("(== (> 1 2) false)"), "Parser: Equality vs Comparison");
}

int main() {
    testParser();
    printSummary();
    return 0;
}