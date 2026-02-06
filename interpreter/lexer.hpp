#pragma once
#include "token.hpp"
#include <string>
#include <string_view>
#include <vector>
#include <cctype>
#include <unordered_map>

// Lexer class declaration
class Lexer {
    public:
        // Construct lexer with a copy/move of source
        // 'explicit' stops calls like:
        // Lexer lex = 'hello'; (invalid)
        explicit Lexer(std::string src);

        // Get full source buffer
        // Lexer owns _source for its lifetime
        const std::string& get_src() const { return _source; }

        // Given a Token and source, return substring found in Token (lexeme)
        std::string_view getLexeme(const Token& token, std::string_view source);

        // Tokenize the entire source and return a vector of Tokens
        std::vector<Token> tokenize();
    
    private:
        // Look ahead in the input without consuming characters.
        // Returns '\0' when peeking past _end
        char peek(int offset=0) const;

        // Returns true if past or at the end of source buffer
        bool check_eof() const;

        // Consume and return the current character
        char advance();

        
        // Decide what kind of token starts at _cur and call the correct subfunction
        Token lexCur();

        // Lex [A-Za-z_][A-Za-z0-9_]* and decide if it's a keyword or identifier
        Token lexIdentifierKeyword();

        // Lex integer or float literal 
        Token lexNumber();

        // Lex string literal
        Token lexString();

        // Lex char literal
        Token lexChar();

        // Lex operators and delimiters
        Token lexOperatorDelimiter();

        // Create a Token that stores relevant lexeme information
        Token createToken(TokenType type, const char* start, const char* end, SourcePosition position);
        
        // Create an error Token that records a message
        // Eventually used for error reporting
        Token errorToken(std::string message, SourcePosition position);

        // Owned source code text
        std::string _source;

        // Points one past the last character 
        const char* _end = nullptr;

        // Points to the current character
        const char* _cur = nullptr;

        // Points to the first character in _source
        const char* _base = nullptr;

        // true when errorToken() is called atleast once
        bool _hasError = false;

        // Current source position (line/col) for Token position
        SourcePosition _pos{};

        // Storage for error messages, stored by errorToken()
        std::vector<std::string> _errors;
};