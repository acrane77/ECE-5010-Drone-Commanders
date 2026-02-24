#include "parser.hpp"

// Public entry point: Begin parsing tokens
// Returns an optional vector of pointers to Statements on success, std::nullopt on failure (error)
std::optional<std::vector<std::unique_ptr<Statement>>> Parser::parse() {
    std::vector<std::unique_ptr<Statement>> statements;
    bool err = false;

    while (!isAtEnd()) {
        try {
            statements.push_back(declaration());
        } 
        catch (const ParseError& error) {
            synchronize();
            err = true;
        }
    }

    if (err) return std::nullopt;
    return statements;
}

std::unique_ptr<Statement> Parser::declaration() {
    if (match(TokenType::INT) || match(TokenType::FLOAT) || match(TokenType::CHAR) || match(TokenType::STRING) || match(TokenType::BOOL)) {
        return varDeclaration();
    }

    return statement();
}

std::unique_ptr<Statement> Parser::varDeclaration() {
    Token type = previous();
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");

    bool isArray = false;
    std::optional<Expr> arraySize = std::nullopt;

    if (match({TokenType::OPEN_SQ_BRACE})) {
        isArray = true;
        
        if (!check(TokenType::CLOSE_SQ_BRACE)) {
            arraySize = expression(); 
        }
        consume(TokenType::CLOSE_SQ_BRACE, "Expect ']' after array size.");
    }

    std::optional<Expr> initializer = std::nullopt;
    if (match({TokenType::EQUAL})) {
        initializer = expression();
    }

    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    
    return std::make_unique<Declaration>(type, name, std::move(initializer), isArray, std::move(arraySize));
}

std::unique_ptr<Statement> Parser::statement() {
    if (match(TokenType::IF)) {
        return ifStatement();
    }
    if (match(TokenType::WHILE)) {
        return whileStatement();
    }
    if (match(TokenType::FOR)) {
        return forStatement();
    }
    if (match(TokenType::OPEN_BRACE)) {
        return block();
    }
    if (match(TokenType::BREAK)) {
        return breakStatement();
    }
    if (match(TokenType::CONTINUE)) {
        return continueStatement();
    }

    return expressionStatement();
}

std::unique_ptr<Statement> Parser::block() {
    std::vector<std::unique_ptr<Statement>> statements;

    while (!check(TokenType::CLOSE_BRACE) && !isAtEnd()) {
        statements.push_back(declaration());
    }

    consume(TokenType::CLOSE_BRACE, "Expect '}' at end of block.");
    return std::make_unique<Block>(std::move(statements));
}

std::unique_ptr<Statement> Parser::expressionStatement() {
    Expr expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");

    return std::make_unique<Expression>(std::move(expr));
}

std::unique_ptr<Statement> Parser::ifStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'if'");
    Expr condition = expression();
    consume(TokenType::CLOSE_PAREN, "Expect ')' after condition");

    std::unique_ptr<Statement> thenBranch = statement();
    std::unique_ptr<Statement> elseBranch = nullptr;

    if (match(TokenType::ELSE)) {
        elseBranch = statement();
    }

    return std::make_unique<If>(std::move(condition), std::move(thenBranch), std::move(elseBranch));
}

std::unique_ptr<Statement> Parser::whileStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'while'");
    Expr condition = expression();
    consume(TokenType::CLOSE_PAREN, "Expect ')' after condition.");

    std::unique_ptr<Statement> body = statement();

    return std::make_unique<While>(std::move(condition), std::move(body));
}

std::unique_ptr<Statement> Parser::forStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'for'");

    // Initializer
    std::unique_ptr<Statement> initializer;
    if (match(TokenType::SEMICOLON)) {
        initializer = nullptr;
    }
    else if (match(TokenType::INT) || match(TokenType::FLOAT) || match(TokenType::BOOL) || match(TokenType::CHAR) || match(TokenType::STRING)) {
        initializer = varDeclaration(); 
    }
    else {
        initializer = expressionStatement();
    }

    // Condition
    std::optional<Expr> condition = std::nullopt;
    if (!check(TokenType::SEMICOLON)) {
        condition = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition");

    // Increment
    std::optional<Expr> increment = std::nullopt;
    if (!check(TokenType::CLOSE_PAREN)) {
        increment = expression();
    }
    consume(TokenType::CLOSE_PAREN, "Expect ')' after for clause");

    std::unique_ptr<Statement> body = statement();

    // Desugar for loop to turn into a while loop
    std::unique_ptr<Statement> incrementStmt = nullptr;
    if (increment.has_value()) {
        incrementStmt = std::make_unique<Expression>(std::move(increment.value()));
    }

    // Wrap the body in a While loop, passing the increment directly to the While node
    Expr whileCondition = condition.has_value() ? std::move(condition.value()) : Literal{true};
    body = std::make_unique<While>(std::move(whileCondition), std::move(body), std::move(incrementStmt));

    // Prepend the initializer by wrapping everything in one final Block
    if (initializer != nullptr) {
        std::vector<std::unique_ptr<Statement>> forStmts;
        forStmts.push_back(std::move(initializer));
        forStmts.push_back(std::move(body));
        body = std::make_unique<Block>(std::move(forStmts));
    }

    return body;
}

std::unique_ptr<Statement> Parser::breakStatement() {
    Token keyword = previous();
    consume(TokenType::SEMICOLON, "Expect ';' after 'break'");
    return std::make_unique<Break>(std::move(keyword));
}

std::unique_ptr<Statement> Parser::continueStatement() {
    Token keyword = previous();
    consume(TokenType::SEMICOLON, "Expect ';' after 'continue'");
    return std::make_unique<Continue>(std::move(keyword));
}

Expr Parser::logicOR() {
    Expr expr = logicAND(); // Higher precedence

    // Create OR token expression
    while (match(TokenType::OR)) {
        Token op = previous();
        Expr right = logicAND();

        expr = Expr(std::make_unique<Logical>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::logicAND() {
    Expr expr = equality(); // Higher precedence

    // Create AND token expression
    while(match(TokenType::AND)) {
        Token op = previous();
        Expr right = equality();
        expr = Expr(std::make_unique<Logical>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::ternary() {
    Expr expr = logicOR();

    if (match(TokenType::QUESTION)) {
        Expr thenBranch = expression();
        consume(TokenType::COLON, "Expect ':' after else if branch of ternary operator");
        Expr elseBranch = ternary();

        expr = std::make_unique<Ternary>(std::move(expr), std::move(thenBranch), std::move(elseBranch));
    }

    return expr;
}

Expr Parser::assignment() {
    Expr expr = ternary(); // Parse LHS (usually variable)

    // Assignment operator '='
    if (match(TokenType::EQUAL)) {
        Token equals = previous();
        Expr value = assignment();

        // Variable assignment
        if (std::holds_alternative<Variable>(expr)) {
            Token name = std::get<Variable>(expr).name;
            return Expr(std::make_unique<Assignment>(std::move(value), name));
        }

        // Array assignment
        else if (std::holds_alternative<std::unique_ptr<ArrayGet>>(expr)) {
            auto& get = std::get<std::unique_ptr<ArrayGet>>(expr);
            return std::make_unique<ArraySet>(std::move(get->left), get->bracket, std::move(get->index), std::move(value));
        }
        throw error(equals, "Invalid assignment target.");
    }

    TokenType type = peek().type;
    if (type == TokenType::PLUS_EQUALS || type == TokenType::MINUS_EQUALS || type == TokenType::MUL_EQUALS || type == TokenType::DIV_EQUALS || type == TokenType::MOD_EQUALS) {
        Token op = advance();
        Expr value = assignment();

        // Change operator (+= -> +)
        switch(op.type) {
            case TokenType::PLUS_EQUALS: op.type = TokenType::PLUS; op.length = 1; break;
            case TokenType::MINUS_EQUALS: op.type = TokenType::MINUS; op.length = 1; break;
            case TokenType::MUL_EQUALS: op.type = TokenType::STAR; op.length = 1; break;
            case TokenType::DIV_EQUALS: op.type = TokenType::SLASH; op.length = 1; break;
            case TokenType::MOD_EQUALS: op.type = TokenType::PERCENT; op.length = 1; break;
        }

        // Variable compound assignment (a += 1)
        if (std::holds_alternative<Variable>(expr)) {
            Token name = std::get<Variable>(expr).name;
            Expr var = Variable{name};
            auto binary = std::make_unique<Binary>(std::move(var), op, std::move(value));
            return Expr(std::make_unique<Assignment>(Expr(std::move(binary)), name));
        }
        // Array compound assignment (arr[0] += 1)
        else if (std::holds_alternative<std::unique_ptr<ArrayGet>>(expr)) {
            auto& get = std::get<std::unique_ptr<ArrayGet>>(expr);

            // Mini AST cloner to copy Variables (arr) and Literals (0). 
            auto cloneExpr = [](const Expr& e) -> Expr {
                if (std::holds_alternative<Variable>(e)) return Variable{std::get<Variable>(e).name};
                if (std::holds_alternative<Literal>(e)) return Literal{std::get<Literal>(e).value};
                throw std::runtime_error("not fully implemented yet");
            }; 

            // Create a clone of the "arr[0]" access for the right side of the equation
            Expr leftClone = cloneExpr(get->left);
            Expr indexClone = cloneExpr(get->index);
            Expr getClone = std::make_unique<ArrayGet>(std::move(leftClone), get->bracket, std::move(indexClone));

            // Create binary operation: (arr[0] + value)
            Expr binary = std::make_unique<Binary>(std::move(getClone), op, std::move(value));

            // Create assignment: arr[0] = (arr[0] + value)
            return Expr(std::make_unique<ArraySet>(std::move(get->left), get->bracket, std::move(get->index), std::move(binary)));
        }

        throw error(op, "Invalid assignment target.");
    }

    return expr;
}

Expr Parser::expression() {
    // Temp: just return assignment
    return assignment();
}

Expr Parser::equality() {
    Expr expr = comparison(); // Higher precedence

    // != and == equality operators
    while(match(TokenType::NOT_EQUAL) || match(TokenType::EQUAL_EQUAL)) {
        Token op = previous();
        Expr right = comparison();

        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::comparison() {
    Expr expr = term(); // Higher precedence

    // Comparison operators, <, >, <=, etc
    while (match(TokenType::GREATER_THAN) || match(TokenType::GREATER_EQUAL) || match(TokenType::LESS_THAN) || match(TokenType::LESS_EQUAL)) {
        Token op = previous();
        Expr right = term();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::term() {
    Expr expr = factor();

    // +/- operators
    while (match(TokenType::MINUS) || match(TokenType::PLUS)) {
        Token op = previous();
        Expr right = factor();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::factor() {
    Expr expr = unary();

    // *,/,% operators
    while (match(TokenType::SLASH) || match(TokenType::STAR) || match(TokenType::PERCENT)) {
        Token op = previous();
        Expr right = unary();
        expr = Expr(std::make_unique<Binary>(std::move(expr), op, std::move(right)));
    }

    return expr;
}

Expr Parser::postfix() {
    // Binds tighter than prefix operators so we call primary
    Expr expr = primary();

    // Loops to handle repeated postfix ops (i++)
    while (true) {
        if (match(TokenType::OPEN_SQ_BRACE)) {
            Token bracket = previous();
            Expr index = expression();
            consume(TokenType::CLOSE_SQ_BRACE, "Expect ']' after array index.");

            expr = std::make_unique<ArrayGet>(std::move(expr), std::move(bracket), std::move(index));
        }
        else if (match(TokenType::INCREMENT) || match(TokenType::DECREMENT)) {
            Token op = previous();
            expr = std::make_unique<UnaryPostfix>(std::move(expr), std::move(op));
        }
        else break;
    }

    return expr;
}

Expr Parser::unary() {
    // Recursively check for prefix operators (++i, !!true)
    if (match(TokenType::NOT) || match(TokenType::MINUS) || match(TokenType::INCREMENT) || match(TokenType::DECREMENT) || match(TokenType::SIZEOF)) {
        Token op = previous();
        Expr right = unary();
        return Expr(std::make_unique<UnaryPrefix>(op, std::move(right)));
    }

    // Check for postfix operators if there are no prefix
    return postfix();
}

Expr Parser::primary() {
    // Bool literals
    if (match(TokenType::FALSE)) return Expr(Literal(false));
    if (match(TokenType::TRUE)) return Expr(Literal(true));
    
    // Int literals
    if (match(TokenType::INT_LITERAL)) {
        std::string_view lexeme = getLexeme(previous());
        int value = 0;
        
        // Parse numbers until end of numbers
        auto [ptr, ec] = std::from_chars(lexeme.data(), lexeme.data() + lexeme.size(), value);
        
        if (ec == std::errc()) return Literal(value);

        throw error(previous(), "Invalid int literal");
    }   

    // Float literal
    if (match(TokenType::FLOAT_LITERAL)) {
        std::string_view lexeme = getLexeme(previous());
        float value = 0.0f;

        // Parse numbers until 'f' suffix or end of numbers
        auto [ptr, ec] = std::from_chars(lexeme.data(), lexeme.data() + lexeme.size(), value);

        if (ec == std::errc()) return Literal(value);

        throw error(previous(), "Invalid float literal.");
    }

    // String literals
    if (match(TokenType::STR_LITERAL)) {
        std::string_view lexeme = getLexeme(previous());

        // Remove first and last characters (quotes)
        std::string value{lexeme.substr(1, lexeme.size() - 2)};

        return Literal(value);
    }
    
    // Grouping
    if (match(TokenType::OPEN_PAREN)) {
        Expr expr = expression();
        consume(TokenType::CLOSE_PAREN, "Expect ')' after expression");
        return Expr(std::make_unique<Grouping>(std::move(expr)));
    }

    // C-Array
    if (match(TokenType::OPEN_BRACE)) {
        std::vector<Expr> elements;

        if (!check(TokenType::CLOSE_BRACE)) {
            elements.push_back(expression());

            while (match(TokenType::COMMA)) {
                elements.push_back(expression());
            }
        }
        consume(TokenType::CLOSE_BRACE, "Expect '}' after array of elements.");
        return std::make_unique<ArrayLiteral>(std::move(elements));
    }

    // Variables
    if (match(TokenType::IDENTIFIER)) {
        return Variable{ previous() };
    }

    throw error(peek(), "Expect expression.");
}

// Recover from panic mode, when an error occurs we skip
// until we find a sync point to stop cascading errors.
void Parser::synchronize() {
    advance();

    while (!isAtEnd()) {
        if (previous().type == TokenType::SEMICOLON) return;

        switch (peek().type) {
            case TokenType::IF :
            case TokenType::WHILE :
            case TokenType::FOR :
            case TokenType::RETURN :
            case TokenType::BREAK :
            case TokenType::CONTINUE :
            case TokenType::INT :
            case TokenType::FLOAT :
            case TokenType::BOOL :
            case TokenType::STRING :
            case TokenType::VOID :
                return;
        }

        advance();
    }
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

    throw error(peek(), message);
}

std::string_view Parser::getLexeme(const Token& t) const {
    return source.substr(t.start, t.length);
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

ParseError Parser::error(Token token, std::string_view message) {
    if (token.type == TokenType::END_OF_FILE) {
        fprintf(stderr, "[line %d] Error at end: %*s\n", token.pos.line, (int)message.size(), message.data());
    } 
    else {
        fprintf(stderr, "[line %d] Error at '%.*s': %.*s\n", token.pos.line, (int)token.length, getLexeme(token).data(), (int)message.size(), message.data());
    }

    return ParseError();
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

