#include <iostream>
#include <vector>
#include "lexer.hpp"
#include "common-tests.hpp" 

void testLexer() {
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
<<<<<<< HEAD
    
    // Test 6: xxx
    {

=======

    // Test 6: Control Flow Keywords
    {
        Lexer lex("if else true false");
        auto tokens = lex.tokenize();

        assertEqual((int)tokens[0].type, (int)TokenType::IF, "Lexer: 'if' keyword");
        assertEqual((int)tokens[1].type, (int)TokenType::ELSE, "Lexer: 'else' keyword");
        assertEqual((int)tokens[2].type, (int)TokenType::TRUE, "Lexer: 'true' keyword");
        assertEqual((int)tokens[3].type, (int)TokenType::FALSE, "Lexer: 'false' keyword");
    }
        // Test 7: Compound "Else If" 
    {
        Lexer lex("else if");
        auto tokens = lex.tokenize();

        assertEqual((int)tokens[0].type, (int)TokenType::ELSE, "Lexer: 'else if' starts with ELSE");
        assertEqual((int)tokens[1].type, (int)TokenType::IF, "Lexer: 'else if' followed by IF");
    }

    // Test 8: Loop Keywords
    {
        Lexer lex("while for break continue");
        auto tokens = lex.tokenize();

        assertEqual((int)tokens[0].type, (int)TokenType::WHILE, "Lexer: 'while' keyword");
        assertEqual((int)tokens[1].type, (int)TokenType::FOR, "Lexer: 'for' keyword");
        assertEqual((int)tokens[2].type, (int)TokenType::BREAK, "Lexer: 'break' keyword");
        assertEqual((int)tokens[3].type, (int)TokenType::CONTINUE, "Lexer: 'continue' keyword");
    }

    // Test 9: Logical and Ternary Operators
    {
        Lexer lex("&& || ! ? :");
        auto tokens = lex.tokenize();
        
        assertEqual((int)tokens[0].type, (int)TokenType::AND, "Lexer: '&&' operator"); 
        assertEqual((int)tokens[1].type, (int)TokenType::OR, "Lexer: '||' operator");
        assertEqual((int)tokens[2].type, (int)TokenType::NOT, "Lexer: '!' operator");
        assertEqual((int)tokens[3].type, (int)TokenType::QUESTION, "Lexer: '?' operator");
        assertEqual((int)tokens[4].type, (int)TokenType::COLON, "Lexer: ':' operator");
    }

    // Test 10: Arrays & Brackets
    {
        Lexer lex("int arr[5] = {1, 2};");
        auto tokens = lex.tokenize();
        
        assertEqual((int)tokens.size(), 13, "Lexer: Array declaration token count");
        assertEqual((int)tokens[2].type, (int)TokenType::OPEN_SQ_BRACE, "Lexer: '['");
        assertEqual((int)tokens[4].type, (int)TokenType::CLOSE_SQ_BRACE, "Lexer: ']'");
        assertEqual((int)tokens[6].type, (int)TokenType::OPEN_BRACE, "Lexer: '{'");
        assertEqual((int)tokens[8].type, (int)TokenType::COMMA, "Lexer: ','");
        assertEqual((int)tokens[10].type, (int)TokenType::CLOSE_BRACE, "Lexer: '}'");
    }

    // Test 11: Function Keywords and Punctuation
    {
        Lexer lex("void func(int a, float b) { return; }");
        auto tokens = lex.tokenize();
        
        assertEqual((int)tokens.size(), 14, "Lexer: Function tokens count");
        assertEqual((int)tokens[0].type, (int)TokenType::VOID, "Lexer: 'void' keyword");
        assertEqual((int)tokens[2].type, (int)TokenType::OPEN_PAREN, "Lexer: '(' opening parameter list");
        assertEqual((int)tokens[5].type, (int)TokenType::COMMA, "Lexer: ',' comma separator");
        assertEqual((int)tokens[10].type, (int)TokenType::RETURN, "Lexer: 'return' keyword");
    }

    // Test 12: Structs and Properties
    {
        Lexer lex("struct Point { int x; }; p.x = 5;");
        auto tokens = lex.tokenize();
        
        assertEqual((int)tokens.size(), 15, "Lexer: Struct declaration and access token count");
        assertEqual((int)tokens[0].type, (int)TokenType::STRUCT, "Lexer: 'struct' keyword");
        assertEqual((int)tokens[1].type, (int)TokenType::IDENTIFIER, "Lexer: Struct name identifier");
        assertEqual((int)tokens[8].type, (int)TokenType::IDENTIFIER, "Lexer: Instance identifier");
        assertEqual((int)tokens[9].type, (int)TokenType::DOT, "Lexer: '.' operator");
        assertEqual((int)tokens[10].type, (int)TokenType::IDENTIFIER, "Lexer: Property identifier");
>>>>>>> 37c6e188fd1636eea1de91aa5938e17767b51189
    }

    // Test 13: Pointers
    {
        Lexer lex("int* p = &x; *p = 10;");
        auto tokens = lex.tokenize();
        
        assertEqual((int)tokens.size(), 13, "Lexer: Pointer tokens count");
        assertEqual((int)tokens[1].type, (int)TokenType::STAR, "Lexer: STAR token as type modifier");
        assertEqual((int)tokens[4].type, (int)TokenType::AMPERSAND, "Lexer: AMPERSAND token");
        assertEqual((int)tokens[7].type, (int)TokenType::STAR, "Lexer: STAR token as dereference");
    }
}

int main() {
    testLexer();
    printSummary();
    return 0;
}