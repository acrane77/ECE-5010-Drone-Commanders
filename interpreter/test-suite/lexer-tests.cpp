#include <iostream>
#include <vector>
#include "lexer.hpp"
#include "common-tests.hpp" 

void testLexer() {
    std::cout << "\n--- Running Lexer Tests ---\n";

    // Test 1: Basic Keywords & Identifiers
    {
        Lexer lex("int x = 10;");
        auto tokens = lex.tokenize();
        assertEqual((int)tokens.size(), 6, "Lexer: Basic declaration count (int, x, =, 10, ;, EOF)");
        if(tokens.size() > 0) assertEqual((int)tokens[0].type, (int)TokenType::INT, "Lexer: First token is INT");
        if(tokens.size() > 1) assertEqual((int)tokens[1].type, (int)TokenType::IDENTIFIER, "Lexer: Second token is ID");
    }

    // Test 2: Floats vs Ints
    {
        Lexer lex("123 3.14 .5");
        auto tokens = lex.tokenize();
        assertEqual((int)tokens[0].type, (int)TokenType::INT_LITERAL, "Lexer: Int Literal");
        assertEqual((int)tokens[1].type, (int)TokenType::FLOAT_LITERAL, "Lexer: Float Literal");
        assertEqual((int)tokens[2].type, (int)TokenType::FLOAT_LITERAL, "Lexer: Leading dot Float");
    }

    // Test 3: Strings
    {
        Lexer lex("\"Hello\" \"\"");
        auto tokens = lex.tokenize();
        assertEqual((int)tokens[0].type, (int)TokenType::STR_LITERAL, "Lexer: String Literal");
        assertEqual((int)tokens[1].type, (int)TokenType::STR_LITERAL, "Lexer: Empty String");
    }

    // Test 4: Compound Operators
    {
        Lexer lex("+= -= == !=");
        auto tokens = lex.tokenize();
        assertEqual((int)tokens[0].type, (int)TokenType::PLUS_EQUALS, "Lexer: +=");
        assertEqual((int)tokens[3].type, (int)TokenType::NOT_EQUAL, "Lexer: !=");
    }
    
    // Test 5: Comments
    {
        Lexer lex("int /* comment */ x; // single");
        auto tokens = lex.tokenize();
        assertEqual((int)tokens.size(), 4, "Lexer: Skips comments"); // int, x, ;, EOF
    }
    
    // Test 6: xxx
    {

    }
}

int main() {
    testLexer();
    printSummary();
    return 0;
}