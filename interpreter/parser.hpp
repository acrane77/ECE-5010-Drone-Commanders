#include <vector>
#include "token.hpp"
#include "expr.hpp"

class Parser {
    private:
        std::vector<Token> tokens;
        std::string_view source;
        int current = 0;
        
        Expr expression();
        Expr equality();
        Expr comparison();
        Expr term();
        Expr factor();
        Expr unary();
        Expr primary();

        bool match(TokenType type);
        Token consume(TokenType type, std::string_view message);
        Token advance();

        std::string_view getLexeme(const Token& t) const;
        Token previous() const;
        Token peek() const;
        bool isAtEnd() const;
        bool check(TokenType type) const;
    
    public:
        Parser(std::string_view _source, std::vector<Token> _tokens) : tokens(std::move(_tokens)), source(_source) {}
};