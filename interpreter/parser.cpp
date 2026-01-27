#include "parser.hpp"
#include "token.hpp"
#include <charconv>

Expr Parser::expression() {
    // Temp: just return equality
    return equality();
}

Expr Parser::equality() {
    Expr expr = comparison();

    while(match(TokenType::NOT_EQUAL) || match(TokenType::EQUAL_EQUAL)) {
        Token op = previous();
        Expr right = comparison();

        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }

    return false;
}

Token Parser::consume(TokenType type, std::string_view message) {
    if (check(type)) return advance();

    throw std::runtime_error(std::string(message));
}

std::string_view Parser::getLexeme(const Token& t) const {
    return source.substr(t.start, t.length);
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

Token Parser::previous() const {
    return tokens[(current - 1)];
}

Token Parser::peek() const {
    return tokens[current];
}

Expr Parser::comparison() {
    Expr expr = term();

    while (match(TokenType::GREATER_THAN) || match(TokenType::GREATER_EQUAL) || match(TokenType::LESS_THAN) || match(TokenType::LESS_EQUAL)) {
        Token op = previous();
        Expr right = term();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::term() {
    Expr expr = factor();

    while (match(TokenType::MINUS) || match(TokenType::PLUS)) {
        Token op = previous();
        Expr right = factor();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::factor() {
    Expr expr = unary();

    while (match(TokenType::SLASH) || match(TokenType::STAR)) {
        Token op = previous();
        Expr right = unary();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::unary() {
    if (match(TokenType::NOT) || match(TokenType::MINUS)) {
        Token op = previous();
        Expr right = unary();
        return Expr(std::make_unique<Unary>(op, std::move(right)));
    }

    return primary();
}

Expr Parser::primary() {
    if (match(TokenType::FALSE)) return Expr(Literal(false));
    if (match(TokenType::TRUE)) return Expr(Literal(true));
    
    if (match(TokenType::INT_LITERAL)) {
        std::string_view lexeme = getLexeme(previous());
        int value = 0;

        auto [ptr, ec] = std::from_chars(lexeme.data(), lexeme.data() + lexeme.size(), value);
        
        if (ec == std::errc()) return Literal(value);

        // TODO: Parsing error
    }

    if (match(TokenType::STR_LITERAL)) {
        std::string_view lexeme = getLexeme(previous());

        // Remove first and last characters (quotes)
        std::string value{lexeme.substr(1, lexeme.size() - 2)};

        return Literal(value);
    }

    if (match(TokenType::OPEN_PAREN)) {
        Expr expr = expression();
        consume(TokenType::CLOSE_PAREN, "Expect ')' after expression");
        return Expr(std::make_unique<Grouping>(std::move(expr)));
    }

    if (match(TokenType::IDENTIFIER)) {
        return Variable{ previous() };
    }

    throw std::runtime_error("Expected expression");
}