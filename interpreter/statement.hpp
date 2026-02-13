#pragma once
#include <optional>
#include <vector>
#include "expr.hpp"
#include "token.hpp"

struct Expression;
struct Declaration;
struct Block;

struct StatementVisitor {
    virtual ~StatementVisitor() = default;
    virtual void visit(Expression& stmt) = 0;
    virtual void visit(Declaration& stmt) = 0;
    virtual void visit(Block& stmt) = 0;
};

struct Statement {
    virtual ~Statement() = default;
    virtual void accept(StatementVisitor& visitor) = 0;
};

struct Expression : public Statement {
    Expr expr;

    void accept(StatementVisitor& visitor) override;
    Expression(Expr expression) : expr(std::move(expression)) {}
};

struct Declaration : public Statement {
    Token typeToken;
    Token variableToken;
    std::optional<Expr> init;

    void accept(StatementVisitor& visitor) override; 
    Declaration(Token type, Token name, std::optional<Expr> initializer) : typeToken(std::move(type)), variableToken(std::move(name)), init(std::move(initializer)) {}
};

struct Block : public Statement {
    std::vector<std::unique_ptr<Statement>> statements;

    void accept(StatementVisitor& visitor) override;
    Block(std::vector<std::unique_ptr<Statement>> stmts) : statements(std::move(stmts)) {}
};