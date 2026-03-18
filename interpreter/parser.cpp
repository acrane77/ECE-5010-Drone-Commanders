#include <cstdio>
#include "parser.hpp"

extern void (*host_printf_ptr)(const char*);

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
    bool isConst = match(TokenType::CONST);

    if (match(TokenType::STRUCT)) {
        if (isConst) throw error(previous(), "Structs cannot be declared constant.");
        return structDeclaration(); // Struct declaration
    }

    // Built-in primitive types
    bool isPrimitive = match(TokenType::INT) || match(TokenType::FLOAT) || match(TokenType::CHAR) || match(TokenType::STRING) || match(TokenType::BOOL) || match(TokenType::VOID);

    // Custom types 
    bool isCustom = !isPrimitive 
    && check(TokenType::IDENTIFIER) 
    && current + 1 < tokens.size() 
    && (tokens[current + 1].type == TokenType::IDENTIFIER
        || (tokens[current + 1].type == TokenType::STAR 
            && current + 2 < tokens.size() 
            && tokens[current + 2].type == TokenType::IDENTIFIER));

    if (isPrimitive || (isCustom && match(TokenType::IDENTIFIER))) {
        
        // Check if the current Token refers to a function
        if (current + 1 < tokens.size() && tokens[current + 1].type == TokenType::OPEN_PAREN) {
            if (isConst) throw error(previous(), "Functions cannot be declared const.");
            if (depth > 0) throw error(previous(), "Nested function not allowed.");
            
            return function();
        }
        // Otherwise its variable declaration
        return varDeclaration(isConst);
    }

    // Otherwise its a standard statement
    return statement();
}

std::unique_ptr<Statement> Parser::varDeclaration(bool isConst) {
    Token type = previous(); // Type of token in declaration()
    bool isPointer = match(TokenType::STAR);
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");

    bool isArray = false;
    std::optional<Expr> arraySize = std::nullopt;

    // Check if the varDec is an array
    if (match(TokenType::OPEN_SQ_BRACE)) {
        isArray = true;
        
        if (!check(TokenType::CLOSE_SQ_BRACE)) {
            arraySize = assignment(); 
        }
        consume(TokenType::CLOSE_SQ_BRACE, "Expect ']' after array size.");
    }

    // Check for initializer 
    std::optional<Expr> initializer = std::nullopt;
    if (match(TokenType::EQUAL)) {
        initializer = assignment();
    }

    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    
    return std::make_unique<Declaration>(type, name, std::move(initializer), isArray, std::move(arraySize), isPointer, isConst);
}

std::unique_ptr<Statement> Parser::statement() {
    // Dispatch to correct statement method based on TokenType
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

    if (match(TokenType::RETURN)) {
        Token keyword = previous();
        std::optional<Expr> value = std::nullopt;

        // return can be void or have an expression
        if (!check(TokenType::SEMICOLON)) {
            value = assignment();
        }

        consume(TokenType::SEMICOLON, "Expect ';' after return value.");
        return std::make_unique<Return>(keyword, std::move(value));
    }
    
    // Likely an expression
    return expressionStatement();
}

std::unique_ptr<Statement> Parser::block() {
    std::vector<std::unique_ptr<Statement>> statements;
    depth++; // Prevent nested functions

    // Keep parsing declarations until we exit the block or hit EOF
    while (!check(TokenType::CLOSE_BRACE) && !isAtEnd()) {
        statements.push_back(declaration());
    }

    consume(TokenType::CLOSE_BRACE, "Expect '}' at end of block.");
    depth--;

    return std::make_unique<Block>(std::move(statements));
}

std::unique_ptr<Statement> Parser::expressionStatement() {
    // Standard expressions
    Expr expr = assignment();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");

    return std::make_unique<Expression>(std::move(expr));
}

std::unique_ptr<Statement> Parser::ifStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'if'");
    Expr condition = assignment();
    consume(TokenType::CLOSE_PAREN, "Expect ')' after condition");

    // Parse the 'then' branch
    std::unique_ptr<Statement> thenBranch = statement();
    std::unique_ptr<Statement> elseBranch = nullptr;

    // Parse 'else' branch if it exists
    if (match(TokenType::ELSE)) {
        elseBranch = statement();
    }

    return std::make_unique<If>(std::move(condition), std::move(thenBranch), std::move(elseBranch));
}

std::unique_ptr<Statement> Parser::whileStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'while'");
    Expr condition = assignment();
    consume(TokenType::CLOSE_PAREN, "Expect ')' after condition.");

    std::unique_ptr<Statement> body = statement();

    // Fail basic infinite loops fast. (while true or while 1)
    if(std::holds_alternative<Literal>(condition)) {
        Literal l = std::get<Literal>(condition);

        if (std::holds_alternative<int>(l.value)) {
            int val = std::get<int>(l.value);
            if (val == 1) throw error(previous(), "`while(1)` is not allowed, use void tick() {} instead for an infinite loop.");
        }
        else if (std::holds_alternative<bool>(l.value)) {
            bool val = std::get<bool>(l.value);
            if (val == true) throw error(previous(), "`while(true)` is not allowed, use void tick() {} instead for an infinite loop.");
        }
    }

    return std::make_unique<While>(std::move(condition), std::move(body));
}

std::unique_ptr<Statement> Parser::forStatement() {
    consume(TokenType::OPEN_PAREN, "Expect '(' after 'for'");

    // Initializer can be empty or contain a new variable/expression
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

    // Condition (default=true)
    std::optional<Expr> condition = std::nullopt;
    if (!check(TokenType::SEMICOLON)) {
        condition = assignment();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition");

    // Increment
    std::optional<Expr> increment = std::nullopt;
    if (!check(TokenType::CLOSE_PAREN)) {
        increment = assignment();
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
    // Change current state to break
    Token keyword = previous();
    consume(TokenType::SEMICOLON, "Expect ';' after 'break'");
    return std::make_unique<Break>(std::move(keyword));
}

std::unique_ptr<Statement> Parser::continueStatement() {
    // Change current state to continue
    Token keyword = previous();
    consume(TokenType::SEMICOLON, "Expect ';' after 'continue'");
    return std::make_unique<Continue>(std::move(keyword));
}

std::unique_ptr<Statement> Parser::function() {
    Token type = previous(); // Return type
    Token name = consume(TokenType::IDENTIFIER, "Expect function identifier.");
    consume(TokenType::OPEN_PAREN, "Expect '(' after function identifier.");

    std::vector<Parameter> params;
    if (!check(TokenType::CLOSE_PAREN)) {
        while (true) {
            if (params.size() >= 255) { // C limits to 255 params
                error(peek(), "Can't have more than 255 parameters.");
            }

            // Look for type before identifier
            if (!(match(TokenType::INT) || match(TokenType::FLOAT) || match(TokenType::CHAR) || match(TokenType::STRING) || match(TokenType::BOOL) || match(TokenType::IDENTIFIER))) {
                throw error(peek(), "Expect parameter type.");
            }
            Token paramType = previous();
            Token paramName = consume(TokenType::IDENTIFIER, "Expect parameter identifier after type.");
            params.push_back(Parameter{paramName, paramType});

            if (!match(TokenType::COMMA)) break;
        }
    }

    consume(TokenType::CLOSE_PAREN, "Expect ')' after parameters.");
    consume(TokenType::OPEN_BRACE, "Expect '{' before function body.");
    
    // Parse the body as a block and extract the statements
    std::unique_ptr<Statement> bodyStmt = block();
    Block* bodyBlock = static_cast<Block*>(bodyStmt.get());
    std::vector<std::unique_ptr<Statement>> body = std::move(bodyBlock->statements);

    return std::make_unique<Function>(type, name, std::move(params), std::move(body));
}

std::unique_ptr<Statement> Parser::structDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect struct identifier");
    consume(TokenType::OPEN_BRACE, "Expect '{' before struct body.");

    std::vector<std::unique_ptr<Statement>> values;

    while (!check(TokenType::CLOSE_BRACE) && !isAtEnd()) {
        if (match(TokenType::IDENTIFIER) || match(TokenType::INT) || match(TokenType::FLOAT) || match(TokenType::CHAR) || match(TokenType::STRING) || match(TokenType::BOOL)) {
            values.push_back(varDeclaration());
        }
        else {
            throw error(peek(), "Expect value type in struct.");
        }
    }

    consume(TokenType::CLOSE_BRACE, "Expect '}' after struct body.");
    consume(TokenType::SEMICOLON, "Expect ';' after struct declaration.");

    return std::make_unique<Struct>(name, std::move(values));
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
    Expr expr = logicOR(); // Higher precendence

    if (match(TokenType::QUESTION)) {
        Expr thenBranch = assignment(); 
        consume(TokenType::COLON, "Expect ':' after else if branch of ternary operator");
        Expr elseBranch = ternary(); // Allows Ternary nesting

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

        // Struct assignment
        else if (std::holds_alternative<std::unique_ptr<StructGet>>(expr)) {
            auto& get = std::get<std::unique_ptr<StructGet>>(expr);

            return std::make_unique<StructSet>(std::move(get->object), get->name, std::move(value));
        }

        // Pointer assignment
        else if (std::holds_alternative<std::unique_ptr<UnaryPrefix>>(expr)) {
            auto& prefix = std::get<std::unique_ptr<UnaryPrefix>>(expr);

            if (prefix->op.type == TokenType::STAR) {
                return std::make_unique<Reference>(std::move(prefix->right), std::move(value));
            }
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
            default: break;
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
                throw std::runtime_error("not fully implemented yet"); // we only support basic operations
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
        
        // Struct compound assignment
        else if (std::holds_alternative<std::unique_ptr<StructGet>>(expr)) {
            auto& structGet = std::get<std::unique_ptr<StructGet>>(expr);
            
            // Workaround to avoid complex deep copying of AST nodes
            if (std::holds_alternative<Variable>(structGet->object)) {
                Token objName = std::get<Variable>(structGet->object).name;
                Token propName = structGet->name;
                
                Expr leftRead = Variable{objName};
                Expr getExpr = std::make_unique<StructGet>(std::move(leftRead), propName);
                Expr mathExpr = std::make_unique<Binary>(std::move(getExpr), op, std::move(value));
                
                return std::make_unique<StructSet>(Variable{objName}, propName, std::move(mathExpr));
            }
            else throw error(op, "not fully implemented yet"); // we only support basic operations
        }

        // Pointer compound assignment
        else if (std::holds_alternative<std::unique_ptr<UnaryPrefix>>(expr)) {
            auto& prefix = std::get<std::unique_ptr<UnaryPrefix>>(expr);

            if (prefix->op.type == TokenType::STAR) {
                if (std::holds_alternative<Variable>(prefix->right)) {
                    Token name = std::get<Variable>(prefix->right).name;

                    // Desugar complex ops like +=
                    Expr ptrRead = Variable{name};
                    Expr derefRead = std::make_unique<UnaryPrefix>(prefix->op, std::move(ptrRead));
                    Expr mathExpr = std::make_unique<Binary>(std::move(derefRead), op, std::move(value));

                    return std::make_unique<Reference>(Variable{name}, std::move(mathExpr));
                }
                else throw error(op, "not fully implemented yet"); // we only support basic operations
            }
        }
        else throw error(op, "Invalid assignment target.");
    }

    return expr;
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
        if (match(TokenType::OPEN_PAREN)) {
            std::vector<Expr> args;
            if (!check(TokenType::CLOSE_PAREN)) {
                while (true) {
                    if (args.size() >= 255) throw error(peek(), "Functions must have less than 256 arguments");
                    
                    args.push_back(assignment());
                    if (!match(TokenType::COMMA)) break;
                }
            }
            Token paren = consume(TokenType::CLOSE_PAREN, "Expect ')' after arguments.");
            expr = std::make_unique<Call>(std::move(expr), paren, std::move(args));
        }

        else if (match(TokenType::DOT)) {
            Token name = consume(TokenType::IDENTIFIER, "Expect property name after accessor.");
            expr = std::make_unique<StructGet>(std::move(expr), name);
        }

        else if (match(TokenType::OPEN_SQ_BRACE)) {
            Token bracket = previous();
            Expr index = assignment();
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
    if (match(TokenType::NOT) || match(TokenType::MINUS) || match(TokenType::INCREMENT) || match(TokenType::DECREMENT) || match(TokenType::SIZEOF) || match(TokenType::STAR) || match(TokenType::AMPERSAND)) {
        Token op = previous();
        Expr right = unary();
        return Expr(std::make_unique<UnaryPrefix>(op, std::move(right)));
    }

    // If its a '(' its probably a type cast
    else if (check(TokenType::OPEN_PAREN)) {
        // Always safe because EOF has to be the last token in the buffer
        // Since we guarantee that the current token is OPEN_PAREN, current + 1 
        // can never go outside the buffer.
        TokenType next = tokens[current + 1].type;

        if (next == TokenType::INT || next == TokenType::FLOAT || next == TokenType::CHAR || next == TokenType::BOOL) {
            advance();
            Token target = advance();
            bool ptr = match(TokenType::STAR) ? true : false; // check if its a pointer
    
            consume(TokenType::CLOSE_PAREN, "Expect ')' after type cast.");

            Expr right = unary(); 
            return std::make_unique<Cast>(target, ptr, std::move(right)); // Return cast operator
        }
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

        try {
            // String to float
            float value = std::stof(std::string(lexeme));
            return Literal(value);
        }
        catch (std::exception& e) {
            throw error(previous(), "Invalid float literal.");
        }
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
        Expr expr = assignment();
        consume(TokenType::CLOSE_PAREN, "Expect ')' after expression");
        return Expr(std::make_unique<Grouping>(std::move(expr)));
    }

    // C-Array
    if (match(TokenType::OPEN_BRACE)) {
        std::vector<Expr> elements;

        if (!check(TokenType::CLOSE_BRACE)) {
            elements.push_back(assignment());

            while (match(TokenType::COMMA)) {
                elements.push_back(assignment());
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

Expr Parser::call() {
    Expr callee = primary();

    // Handle chained calls
    while (true) {
        if (match(TokenType::OPEN_PAREN)) {
            std::vector<Expr> args;

            if (!check(TokenType::CLOSE_PAREN)) {
                while (true) {
                    if (args.size() >= 255) {
                        throw error(peek(), "Must have less than 256 arguments.");
                    }

                    args.push_back(assignment());

                    if (!match(TokenType::COMMA)) break;
                }
            }

            Token paren = consume(TokenType::CLOSE_PAREN, "Expect ')' after arguments");
            callee = std::make_unique<Call>(std::move(callee), paren, std::move(args));
        }
        else if (match(TokenType::DOT)) {
            Token name = consume(TokenType::IDENTIFIER, "Expect property name after accessor");

            callee = std::make_unique<StructGet>(std::move(callee), name);
        }
        else break;
    }

    return callee;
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
            default: break;
        }

        advance();
    }
}

// Check Token equivalence, advance, and fail if false
bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }

    return false;
}

// Check Token equivalence, advance, and error if false
Token Parser::consume(TokenType type, std::string_view message) {
    if (check(type)) return advance();

    throw error(peek(), message);
}

// Get Token lexeme
std::string_view Parser::getLexeme(const Token& t) const {
    return source.substr(t.start, t.length);
}

// Check Token equivalence without advancing and fail if false
bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

// Throw a Parser error
ParseError Parser::error(Token token, std::string_view message) {
    char buffer[512];

    if (token.type == TokenType::END_OF_FILE) {
        snprintf(buffer, sizeof(buffer), "\nParse Error (%d, %d) at end: %.*s\n", token.pos.line, token.pos.col, (int)message.size(), message.data());
    }
    else {
        snprintf(buffer, sizeof(buffer), "\nParse Error (%d, %d) at '%.*s': %.*s\n", token.pos.line, token.pos.col, (int)token.length, getLexeme(token).data(), (int)message.size(), message.data());
    }

    if (host_printf_ptr != nullptr) host_printf_ptr(buffer);
    else fprintf(stderr, "%s", buffer);

    return ParseError();
}

// Step forward to the next Token
Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

// Check if we are at the end of the Token buffer
bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

// Return previous Token
Token Parser::previous() const {
    return tokens[(current - 1)];
}

// Peek at current Token
Token Parser::peek() const {
    return tokens[current];
}

