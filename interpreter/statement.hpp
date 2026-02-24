#pragma once
#include <optional>
#include <vector>
#include "expr.hpp"
#include "token.hpp"
#include "visitor.hpp"

struct Statement {
    virtual ~Statement() = default;
    virtual void accept(StatementVisitor& visitor) = 0;
};

struct Expression : public Statement {
    Expr expr;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Expression(Expr expression) : expr(std::move(expression)) {}
};

struct Declaration : public Statement {
    Token typeToken;
    Token variableToken;
    std::optional<Expr> init;
    
    bool isArray = false;
    std::optional<Expr> arraySize = std::nullopt;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }

    // Standard variable constructor
    Declaration(Token type, Token name, std::optional<Expr> initializer) : typeToken(std::move(type)), variableToken(std::move(name)), init(std::move(initializer)) {}

    // Array variable constructor
    Declaration(Token type, Token name, std::optional<Expr> initializer, bool isArray, std::optional<Expr> arraySize) : typeToken(std::move(type)), variableToken(std::move(name)), init(std::move(initializer)), isArray(isArray), arraySize(std::move(arraySize)) {}
};

struct Block : public Statement {
    std::vector<std::unique_ptr<Statement>> statements;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Block(std::vector<std::unique_ptr<Statement>> stmts) : statements(std::move(stmts)) {}
};

struct If : public Statement {
    Expr condition;
    std::unique_ptr<Statement> thenBranch;
    std::unique_ptr<Statement> elseBranch; // Optional nullptr

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    If(Expr condition, std::unique_ptr<Statement> thenBranch, std::unique_ptr<Statement> elseBranch) : condition(std::move(condition)), thenBranch(std::move(thenBranch)), elseBranch(std::move(elseBranch)) {}
};

struct While : public Statement {
    Expr condition;
    std::unique_ptr<Statement> body;
    std::unique_ptr<Statement> increment;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    While(Expr condition, std::unique_ptr<Statement> body, std::unique_ptr<Statement> increment=nullptr) : condition(std::move(condition)), body(std::move(body)), increment(std::move(increment)) {}
};

struct Break : public Statement {
    Token keyword;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Break(Token keyword) : keyword(std::move(keyword)) {}
};

struct Continue : public Statement {
    Token keyword;

    void accept(StatementVisitor& visitor) override {
        visitor.visit(*this);
    }
    Continue(Token keyword) : keyword(std::move(keyword)) {}
};