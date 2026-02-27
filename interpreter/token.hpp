#pragma once
#include <cstdint>

// Types of possible tokens
enum class TokenType {
    INT_LITERAL, // Literals (0, 0.1, "hi", 'h')
    FLOAT_LITERAL,
    CHAR_LITERAL,
    STR_LITERAL,

    IDENTIFIER, // User-defined vars

    INT, // Type declarations (int, float, char, str, void)
    FLOAT,
    BOOL,
    CHAR,
    STRING,
    VOID,
    
    OPEN_PAREN, // Delimiters ((, ), {, }, etc)
    CLOSE_PAREN,
    OPEN_BRACE,
    CLOSE_BRACE,
    OPEN_SQ_BRACE,
    CLOSE_SQ_BRACE,
    COMMA, 
    DOT,
    SEMICOLON,

    MINUS, // Mathematical symbols (+, -, *, /, ++, etc)
    DECREMENT,
    MINUS_EQUALS,
    PLUS,
    INCREMENT,
    PLUS_EQUALS,
    SLASH,
    DIV_EQUALS,
    STAR,
    POW,
    MUL_EQUALS,
    PERCENT,
    MOD_EQUALS,

    GREATER_THAN, // Comparison operators (>, <, <=, >=, etc)
    GREATER_EQUAL,
    LESS_THAN,
    LESS_EQUAL,
    EQUAL,
    EQUAL_EQUAL,
    NOT,
    NOT_EQUAL,
    QUESTION,
    COLON,

    AND, // Control flow (&&, ||, for, while, etc)
    OR,  // Technically || and && are "Operators" in lexer.cpp
    IF,  // to avoid creating a control flow set with just these strings inside
    ELSE,
    FOR,
    WHILE,
    RETURN,
    BREAK,
    CONTINUE,

    TRUE, // Boolean values (true, false)
    FALSE,

    SIZEOF, // Custom functionality like sizeof()
    STRUCT,
    
    END_OF_FILE, // End of File/Error/Empty Tokens
    ERR,
    EMPTY
};

// Holds position of Token in source
struct SourcePosition {
    int line = 1;
    int col = 0;
};

// Token stores data about one lexeme in source
struct Token {

    // Type of token (above)
    TokenType type = TokenType::EMPTY;

    // Where the token begins (line/col)
    SourcePosition pos{};

    // Byte offset of Token in source (where it begins)
    uint32_t start = 0;

    // Length of lexeme in bytes
    uint32_t length = 0; 

    // If this token is an error
    // -1 means no error
    int32_t error = -1;
};
