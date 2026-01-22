#include "lexer.hpp"
#include <cctype>
#include <unordered_set>
#include <unordered_map>

// Maps string_view to TokenType
static const std::unordered_map<std::string_view, TokenType> validToType = {
    {"int", TokenType::INT},
    {"float", TokenType::FLOAT},
    {"char", TokenType::CHAR},
    {"bool", TokenType::BOOL},
    {"str", TokenType::STRING},
    {"void", TokenType::VOID},

    {"(", TokenType::OPEN_PAREN},
    {")", TokenType::CLOSE_PAREN},
    {"{", TokenType::OPEN_BRACE},
    {"}", TokenType::CLOSE_BRACE},
    {"[", TokenType::OPEN_SQ_BRACE},
    {"]", TokenType::CLOSE_SQ_BRACE},
    {";", TokenType::SEMICOLON},
    
    {",", TokenType::COMMA},
    {".", TokenType::DOT},
    {"-", TokenType::MINUS},
    {"--", TokenType::DECREMENT},
    {"-=", TokenType::MINUS_EQUALS},
    {"+", TokenType::PLUS},
    {"++", TokenType::INCREMENT},
    {"+=", TokenType::PLUS_EQUALS},
    {"/", TokenType::SLASH},
    {"/=", TokenType::DIV_EQUALS},
    {"*", TokenType::STAR},
    {"**", TokenType::POW},
    {"*=", TokenType::MUL_EQUALS},
    {"%", TokenType::PERCENT},
    {"%=", TokenType::MOD_EQUALS},

    {">", TokenType::GREATER_THAN},
    {">=", TokenType::GREATER_EQUAL},
    {"<", TokenType::LESS_THAN},
    {"<=", TokenType::LESS_EQUAL},
    {"=", TokenType::EQUAL},
    {"==", TokenType::EQUAL_EQUAL},
    {"!", TokenType::NOT},
    {"!=", TokenType::NOT_EQUAL},
    
    {"&&", TokenType::AND},
    {"||", TokenType::OR},
    {"if", TokenType::IF},
    {"else", TokenType::ELSE},
    {"for", TokenType::FOR},
    {"while", TokenType::WHILE},
    {"return", TokenType::RETURN},
    {"break", TokenType::BREAK},
    {"continue", TokenType::CONTINUE},

    {"true", TokenType::TRUE},
    {"false", TokenType::FALSE},
};

// Valid keywords
static const std::unordered_set<std::string_view> Keywords = {
    "int",
    "float",
    "char",
    "str",
    "bool",
    "void",
    "if",
    "else",
    "for",
    "while",
    "break",
    "continue",
    "return",
};

// Valid operators
static const std::unordered_set<std::string_view> Operators = {
    "*",
    "/",
    "+",
    "-",
    "%",
    "=",
    "<",
    ">",
    "!",
    "==",
    "<=",
    ">=",
    "!=",
    "&&",
    "||",
    "++",
    "--",
    "**",
    "+=",
    "-=",
    "*=",
    "%=",
    "/="
};

// Valid delimiters
static const std::unordered_set<std::string_view> Delimiters = {
    "(",
    ")",
    "{",
    "}",
    "[",
    "]",
    ",",
    ".",
    ";"
};

// Constructor
Lexer::Lexer(std::string source) : _source(std::move(source)) { 
    // Source now owned by Lexer obj
    // _base/_cur/_end are pointers to source
    // '_' before identifier is used to show "global" var
    _base = _source.data();
    _cur = _base; 
    _end = _base + _source.size();
}

// Scans the entire input and returns a vector of Token objects
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> buf; // Buffer containing tokens
    buf.reserve(256); // Avoid reallocation for small files.

    while (!check_eof()) { // Lex until EOF char

        while (!check_eof()) {
            char c = peek();
            
            // Skip whitespace
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { advance(); continue; }

            // Skip single-line comments: //
            if (c == '/' && peek(1) == '/') {
                while (!check_eof() && peek() != '\n') advance();

                if (!check_eof()) advance(); // Consume '\n'
                continue; 
            }

            // Skip multi-line comments: /* */
            if (c == '/' && peek(1) == '*') { 
                advance(); advance(); // Consume /*
                
                char prev = '\0';
                while (!check_eof()) {
                    char ch = advance();
                    if (prev == '*' && ch == '/') { break; }
                    prev = ch;
                }

                if (check_eof()) { // Keep lexing on error to show multiple errors at once.
                    buf.push_back(errorToken("Unterminated block comment", _pos));
                }
                continue;
            }
            
            // Breaks out of inside loop when char is valid
            break;
        }

        if (check_eof()) break;
        
        // Lex the next token starting at _cur
        Token token = lexCur();
        buf.push_back(token);
    }
    
    // Emit EOF token at end of buffer
    SourcePosition pos = _pos;
    buf.push_back(createToken(TokenType::END_OF_FILE, _cur,_cur, pos));

    return buf;
}

// Look at a character without consuming it.
char Lexer::peek(int offset) const {
    const char* posPtr = _cur + offset;

    if (posPtr >= _end) return '\0'; // Returns '\0' if peeking past the end.
    return *posPtr;
}

// True if the current pointer is at or past the EOF
bool Lexer::check_eof() const {
    return _cur >= _end;
}

// Consume current character and move _cur forward by 1
char Lexer::advance() {
    if (_cur >= _end) return '\0'; // Returns '\0' if advancing past the end.
    char c = (*_cur++);

    if (c == '\n') { _pos.line++; _pos.col = 0; }
    else _pos.col++;
    return c; 
}

// Builds and returns a Token from given pointers
Token Lexer::createToken(TokenType type, const char* start, const char* end, SourcePosition startPos) {
    return Token{ .type = type, .pos = startPos, .start = static_cast<uint32_t>(start - _base), .length = static_cast<uint32_t>(end - start), .error = -1 };
}

// Records an error and pushes it into the buffer.
Token Lexer::errorToken(std::string message, SourcePosition position) {
    _errors.push_back(std::move(message));
    int32_t id = static_cast<int32_t>(_errors.size() - 1);
    _hasError = true;

    return Token{ .type = TokenType::ERR, .pos = position, .start = static_cast<uint32_t>(_cur - _base), .length = 0, .error = id };
}

// Get and return the substring the Token points to
std::string_view Lexer::getLexeme(const Token& token, std::string_view source) {
    if (token.start > source.size()) return {};
    size_t start = token.start;
    size_t length = token.length;

    // Clamp length to remain within source.
    if (start + length > source.size()) {
        length = source.size() - start;
    }

    return source.substr(start, length);
}

// Decide which lexing subfunction to call based on first char
Token Lexer::lexCur() {
    char c = peek();
    SourcePosition startPos = _pos;

    // Identifier/keyword starts with [A-Za-z_]
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') { 
        return lexIdentifierKeyword();
    }

    // Numbers start with digit or '.' followed by digit
    else if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && std::isdigit(static_cast<unsigned char>(peek(1))))) {
        return lexNumber();
    }
    
    // String literals start with "
    else if (c == '"') {
        return lexString();
    }

    // Char literals start with '
    else if (c == '\'') {
        return lexChar();
    }
    
    // Else it has to be an op/delim
    else {
        return lexOperatorDelimiter(); 
    }

    // Note: lexOperatorDelimiter() will emit an error token if it doesn't recognize the char so calling it under else is safe.
}

// Reads an identifier sequence: [A-Za-z_][A-Za-z0-9_]*
Token Lexer::lexIdentifierKeyword() {
    const char* start = _cur;
    SourcePosition startPos = _pos;

    // Consume as long as it is alnum or _
    for (char c = peek(); std::isalnum(static_cast<unsigned char>(c)) || c == '_'; c = peek()) advance();

    const char* end = _cur;
    std::string_view text(start, (size_t)(end-start));

    // Check for boolean values
    if (text == "true") {
        return createToken(TokenType::TRUE, start, end, startPos);
    }
    
    else if (text == "false") { 
        return createToken(TokenType::FALSE, start, end, startPos);
    }

    // If its in Keywords, find its TokenType and emit.
    else if (Keywords.contains(text)) {
        return createToken(validToType.at(text), start, end, startPos);
    }

    // Else it has to be an identifier
    return createToken(TokenType::IDENTIFIER, start, end, startPos);
}

// Reads an integer or floating point literal
Token Lexer::lexNumber() {
    const char* start = _cur;
    SourcePosition startPos = _pos;

    bool isFloat = false;

    // Consume integer parts
    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();

    // Optional fraction part: '.' followed by any digit.
    // Note: " 123. " not floating point
    char c = peek();
    if (c == '.' && std::isdigit(static_cast<unsigned char>(peek(1)))) {
        isFloat = true;
        advance(); // consume '.'

        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    }

    else if (c == '.') {
        advance(); // silently consume '.' (for 123. case)
    }

    const char* end = _cur;

    // If 123. case happens, push end back
    if (!isFloat && end > start && *(end - 1) == '.') end -= 1;

    return createToken(isFloat ? TokenType::FLOAT_LITERAL : TokenType::INT_LITERAL, start, end, startPos);
}

// Reads a string literal beginning at "
Token Lexer::lexString() {
    const char* start = _cur;
    SourcePosition startPos = _pos;

    advance(); // Consume opening "

    while (!check_eof()) {
        char c = advance();

        // Token spans from opening to closing quote
        if (c == '"') {
            return createToken(TokenType::STR_LITERAL, start, _cur, startPos);
        }

        // Skip escape character as part of the literal
        if (c == '\\') {
            if (!check_eof()) advance();
        }
    }

    // Return error token if EOF is found before closing "
    return errorToken("Unterminated string literal", startPos);
}

// Reads a character literal beginning at '
Token Lexer::lexChar() {
    const char* start = _cur;
    SourcePosition startPos = _pos;

    advance(); // Consume opening '

    // Same process as lexString()
    while (!check_eof()) {
        char c = advance();

        if (c == '\'') {
            return createToken(TokenType::CHAR_LITERAL, start, _cur, startPos);
        }

        if (c == '\\') {
            if (!check_eof()) advance();
        }
    }

    return errorToken("Unterminated char literal", startPos);
}

// Handle operator or delimiter Tokens (found in respective unordered_set(s))
Token Lexer::lexOperatorDelimiter() {
    const char* start = _cur;
    SourcePosition startPos = _pos;
    
    // Attempt 2-character operator/delimiter
    if (_cur + 1 < _end && !std::isalnum(static_cast<unsigned char>(*(_cur + 1))) && *(_cur + 1) != ' ') {
        std::string_view pair(_cur, 2);

        if (Operators.contains(pair)) {
            advance(); advance(); // Consume both chars
            return createToken(validToType.at(pair), start, _cur, startPos);
        }
    }

    // Fall back to 1-character operator/delimiter
    std::string_view ch(_cur, 1);

    if (Operators.contains(ch) || Delimiters.contains(ch)) {
        advance(); // Consume the single char
        return createToken(validToType.at(ch), start, _cur, startPos);
    }

    // Unknown character 
    return errorToken("Unknown Symbol", startPos);
}