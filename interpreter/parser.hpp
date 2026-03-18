#pragma once
#include <vector>
#include <optional>
#include <charconv>
#include <stdexcept>
#include "expr.hpp"
#include "statement.hpp"

// Custom exception class for when the parser hits an error
// Throw this to unwind the stack safely.
struct ParseError : public std::runtime_error {
    ParseError() : std::runtime_error("Parse Error") {}
};

// Parser class declaration
class Parser {
    private:
        std::vector<Token> tokens; // Vector of tokens provided by lexer
        std::string_view source; // Reference to original source code for error printing
        int current = 0; // Index of current token
        int depth = 0;

        // Each method handles the parsing of different statements
        std::unique_ptr<Statement> declaration();
        std::unique_ptr<Statement> varDeclaration(bool isConst=false);
        std::unique_ptr<Statement> statement();
        std::unique_ptr<Statement> expressionStatement();
        std::unique_ptr<Statement> block();
        std::unique_ptr<Statement> ifStatement();
        std::unique_ptr<Statement> whileStatement();
        std::unique_ptr<Statement> forStatement();
        std::unique_ptr<Statement> breakStatement();
        std::unique_ptr<Statement> continueStatement();
        std::unique_ptr<Statement> function();
        std::unique_ptr<Statement> structDeclaration();
        
        // Each method handles a specific level of operator precedence
        Expr assignment(); // Entry point
        Expr logicOR(); // ||
        Expr logicAND(); // &&
        Expr ternary();
        Expr equality(); // ==, !=
        Expr comparison(); // <, >, <=, >=
        Expr term(); // +, -
        Expr factor(); // *, /, %
        Expr unary(); // (prefix) !, -, ++i
        Expr postfix(); // (postfix) ++, --
        Expr primary(); // Literals, Variables, Grouping
        Expr call(); // Function call

        bool match(TokenType type); // Consumes current token if it matches type
        Token consume(TokenType type, std::string_view message); // Consumes current token if it matches type, throws error if not
        Token advance(); // Moves to next token
        ParseError error(Token token, std::string_view message); // Report an error in the code
        void synchronize(); // Recover from 'panic mode'

        std::string_view getLexeme(const Token& t) const; // Get Token t lexeme.
        Token previous() const;// Returns the most recently consumed token.
        Token peek() const; // Returns the current token without consuming it
        bool isAtEnd() const; // Check if we are at the end of token vector
        bool check(TokenType type) const; // Checks if the current token matches TokenType type
        
    
    public:
        // Constructor takes ownership of tokens and view of the source code
        Parser(std::string_view _source, std::vector<Token> _tokens) : tokens(std::move(_tokens)), source(_source) {}

        // Public entry point. Returns std::nullopt if parsing fails.
        std::optional<std::vector<std::unique_ptr<Statement>>> parse();
};


