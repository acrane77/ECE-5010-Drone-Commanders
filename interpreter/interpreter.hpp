#pragma once
#include "visitor.hpp"
#include "statement.hpp"
#include "environment.hpp"
#include <iostream>
#include <variant>
#include <string>
#include <optional>
#include <iostream>

enum class State { NORMAL, BREAK, CONTINUE, RETURN }; 

class Interpreter : public StatementVisitor {
    State currentState = State::NORMAL;

    bool isTruthy(const CValue& val);
    std::shared_ptr<Environment> environment;
    std::string_view source;

    public:
    void interpret(std::vector<std::unique_ptr<Statement>>& statements);
    void execute(Statement& stmt);
    void executeBlock(std::vector<std::unique_ptr<Statement>>& statements, std::shared_ptr<Environment> env);
    CValue evaluate(const Expr& expr);

    void visit(Expression& stmt) override;
    void visit(Declaration& stmt) override;
    void visit(Block& stmt) override;
    void visit(If& stmt) override;
    void visit(While& stmt) override;
    void visit(Break& stmt) override;
    void visit(Continue& stmt) override;

    CValue operator()(const Literal& expr);
    CValue operator()(const std::unique_ptr<Grouping>& expr);
    CValue operator()(const std::unique_ptr<UnaryPrefix>& expr);
    CValue operator()(const std::unique_ptr<Binary>& expr);
    CValue operator()(const std::unique_ptr<Logical>& expr);
    CValue operator()(const std::unique_ptr<Ternary>& expr);
    CValue operator()(const std::unique_ptr<Assignment>& expr);
    CValue operator()(const std::unique_ptr<UnaryPostfix>& expr);
    CValue operator()(const std::unique_ptr<ArrayLiteral>& expr);
    CValue operator()(const std::unique_ptr<ArrayGet>& expr);
    CValue operator()(const std::unique_ptr<ArraySet>& expr);
    CValue operator()(const Variable& expr);

    Interpreter(std::string_view source) : environment(std::make_shared<Environment>(source)), source(source) {}
};
