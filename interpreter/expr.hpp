#include <memory>
#include <any>
#include <string>
#include <variant>
#include "token.hpp"

using CValue = std::variant<int, float, char, bool, std::string>;

template<class... T> struct overload : T... { using T::operator()...; };
template <class... T> overload(T...) -> overload<T...>;

class Binary;
class Unary;
class Literal;
class Grouping;
class Assignment;
class Variable;

using Expr = std::variant<
    std::unique_ptr<Binary>,
    std::unique_ptr<Unary>,
    std::unique_ptr<Grouping>,
    std::unique_ptr<Assignment>,
    Variable,
    Literal
>;

struct Binary {
    Expr left;
    Token op;
    Expr right;

    Binary(Expr _left, Token _op, Expr _right) : left(std::move(_left)), op(std::move(_op)), right(std::move(_right)) {}
};

struct Unary {
    Expr right;
    Token op;

    Unary(Token _op, Expr _right) : right(std::move(_right)), op(std::move(_op)) {}
};

struct Grouping {
    Expr expression;

    Grouping(Expr _exp) : expression(std::move(_exp)) {}
};

struct Assignment {
    Token name;
    Expr value;

    Assignment(Expr _value, Token _name) : name(std::move(_name)), value(std::move(_value)) {}
};

struct Variable {
    Token name;
};

struct Literal {
    CValue value;

    Literal(CValue _value) : value(std::move(_value)) {}
};