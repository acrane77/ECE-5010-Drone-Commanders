#pragma once
#include "visitor.hpp"
#include <iostream>
#include <variant>
#include <string>
#include <optional>
#include <stdexcept>
#include <iostream>

class RuntimeError : public std::runtime_error {
    public:
    const Token& token;

    RuntimeError(const Token& token, std::string_view message) : std::runtime_error(message.data()), token(token) {}
};

class Interpreter {
    public:
    CValue evaluate(const Expr& expr);
    void interpret(const Expr& expr);

    CValue operator()(const Literal& expr);
    CValue operator()(const std::unique_ptr<Grouping>& expr);
    CValue operator()(const std::unique_ptr<UnaryPrefix>& expr);
    CValue operator()(const std::unique_ptr<Binary>& expr);
    CValue operator()(const std::unique_ptr<Assignment>& expr);
    CValue operator()(const std::unique_ptr<UnaryPostfix>& expr);
    CValue operator()(const Variable& expr);

    private:
    bool isTruthy(const CValue& val);
};
