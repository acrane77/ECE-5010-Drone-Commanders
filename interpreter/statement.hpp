#pragma once
#include <optional>
#include <vector>
#include "token.hpp"
#include "visitor.hpp"

// Base class for all AST statement nodes using visitor pattern
struct Statement {
    virtual ~Statement() = default;
    virtual void accept(StatementVisitor& visitor) = 0;
};

// Expression statement ( x = 10 )
struct Expression : public Statement {
    Expr expr; // Expression to evaluate

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Expression(Expr expression) : expr(std::move(expression)) {}
};

// Declaration statement ( int x = 5; or int arr[10]; )
struct Declaration : public Statement {
    Token typeToken; 
    Token variableToken; // Name of the variable
    std::optional<Expr> init; // Initializer is optional ( int x; )
    
    // Special flags for complex declarations
    bool isArray = false; 
    bool isPointer = false;
    bool isConst = false;

    std::optional<Expr> arraySize = std::nullopt;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }

    // Standard variable constructor
    Declaration(Token type, Token name, std::optional<Expr> initializer) : typeToken(std::move(type)), variableToken(std::move(name)), init(std::move(initializer)) {}

    // Complex variable constructor
    Declaration(Token type, Token name, std::optional<Expr> initializer, bool isArray, std::optional<Expr> arraySize, bool isPointer = false, bool isConst = false) : typeToken(std::move(type)), variableToken(std::move(name)), init(std::move(initializer)), isArray(isArray), arraySize(std::move(arraySize)), isPointer(isPointer), isConst(isConst) {}
};

// Block statement { /* ... */}
struct Block : public Statement {
    std::vector<std::unique_ptr<Statement>> statements; // List of statements

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Block(std::vector<std::unique_ptr<Statement>> stmts) : statements(std::move(stmts)) {}
};

// Conditional branching statement (if(...) else if(...) else )
struct If : public Statement {
    Expr condition; // Condition to check
    std::unique_ptr<Statement> thenBranch; // Statement executed if condition is truthy
    std::unique_ptr<Statement> elseBranch; // nullptr if no block exists

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    If(Expr condition, std::unique_ptr<Statement> thenBranch, std::unique_ptr<Statement> elseBranch) : condition(std::move(condition)), thenBranch(std::move(thenBranch)), elseBranch(std::move(elseBranch)) {}
};

// While and For loops
struct While : public Statement {
    Expr condition; // Loop condition
    std::unique_ptr<Statement> body; // Loop body
    std::unique_ptr<Statement> increment; // For loop increment 

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    While(Expr condition, std::unique_ptr<Statement> body, std::unique_ptr<Statement> increment=nullptr) : condition(std::move(condition)), body(std::move(body)), increment(std::move(increment)) {}
};

// Break statement
struct Break : public Statement {
    Token keyword; // break Token

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Break(Token keyword) : keyword(std::move(keyword)) {}
};

// Continue statement
struct Continue : public Statement {
    Token keyword; // continue Token

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Continue(Token keyword) : keyword(std::move(keyword)) {}
};

// Helper struct to store function parameter info
struct Parameter {
    Token name;
    Token type;
};

// Function definition statement
struct Function : public Statement {
    Token name;
    Token type;
    std::vector<Parameter> params; // List of parameters
    std::vector<std::unique_ptr<Statement>> body; // Function body

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }

    Function(Token type, Token name, std::vector<Parameter> params, std::vector<std::unique_ptr<Statement>> body) : type(std::move(type)), name(std::move(name)), params(std::move(params)), body(std::move(body)) {}
};

// Return statement
struct Return : public Statement {
    Token keyword; // return keyword
    std::optional<Expr> value; // Expression being returned (optional nullopt)

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }

    Return(Token keyword, std::optional<Expr> value) : keyword(std::move(keyword)), value(std::move(value)) {}
};

// Struct statement
struct Struct : public Statement {
    Token name; // Identifier
    std::vector<std::unique_ptr<Statement>> data; // Struct data fields

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }

    Struct(Token name, std::vector<std::unique_ptr<Statement>> data) : name(std::move(name)), data(std::move(data)) {}
};