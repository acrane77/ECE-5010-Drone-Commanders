#pragma once
#include <memory>
#include <any>
#include <string>
#include <variant>
#include <vector>
#include "token.hpp"

// Declare CValue elements
struct CArray;
struct CInstance;
struct CPointer;
struct Cast;
class Callable;

// CValue holds a raw runtime variable (int/float/char/bool/str/array)
using CValue = std::variant<
    int, 
    float, 
    char, 
    bool, 
    std::string, 
    std::shared_ptr<CArray>, 
    std::shared_ptr<Callable>,
    std::shared_ptr<CInstance>,
    CPointer
>;

// Helper for visiting variants
template<class... T> struct overload : T... { using T::operator()...; };
template <class... T> overload(T...) -> overload<T...>;

// Types of expressions
class Binary;
class Logical;
class Ternary;
class UnaryPrefix;
class UnaryPostfix;
class Grouping;
class Assignment;
class ArrayLiteral;
class ArrayGet;
class ArraySet;
struct Call;
struct StructGet;
struct StructSet;
struct Reference;

// C Pointer
struct CPointer {
    int address;
    
    bool operator==(const CPointer& other) const { // Pointer ==
        return address == other.address;
    }

    bool operator!=(const CPointer& other) const { // Pointer != (unused but needed for type safety in CValue)
        return address != other.address; 
    }
};

// Variable access: 'x', 'result'
struct Variable {
    Token name;
};

// Literal variable: 123, true, "Hello, World!" 
struct Literal {
    CValue value;

    Literal(CValue _value) : value(std::move(_value)) {}
};

// Core expression type, can be any type of expression (above)
// unique_ptr so no manual management of pointers
using Expr = std::variant<
    std::unique_ptr<Binary>,
    std::unique_ptr<Logical>,
    std::unique_ptr<Ternary>,
    std::unique_ptr<UnaryPrefix>,
    std::unique_ptr<UnaryPostfix>,
    std::unique_ptr<Grouping>,
    std::unique_ptr<Assignment>,
    std::unique_ptr<ArrayLiteral>,
    std::unique_ptr<ArrayGet>,
    std::unique_ptr<ArraySet>,
    std::unique_ptr<StructGet>,
    std::unique_ptr<StructSet>,
    std::unique_ptr<Call>,
    std::unique_ptr<Reference>,
    std::unique_ptr<Cast>,
    Variable,
    Literal
>;

// Binary operation: left + right, left * right
struct Binary {
    Expr left;
    Token op;
    Expr right;

    Binary(Expr _left, Token _op, Expr _right) : left(std::move(_left)), op(std::move(_op)), right(std::move(_right)) {}
};

// Logical operation: left || right, left && right
struct Logical {
    Expr left;
    Token op;
    Expr right;

    Logical(Expr _left, Token _op, Expr _right) : left(std::move(_left)), op(std::move(_op)), right(std::move(_right)) {}
};

// Ternary logical operation
struct Ternary {
    Expr condition;
    Expr thenExpr;
    Expr elseExpr;

    Ternary(Expr condition, Expr thenExpr, Expr elseExpr) : condition(std::move(condition)), thenExpr(std::move(thenExpr)), elseExpr(std::move(elseExpr)) {}
};

// Unary (prefix) operation: -val, !val, ++val
struct UnaryPrefix {
    Expr right;
    Token op;

    UnaryPrefix(Token _op, Expr _right) : right(std::move(_right)), op(std::move(_op)) {}
};

// Postfix operation: val++, val--
struct UnaryPostfix {
    Expr left;
    Token op;

    UnaryPostfix(Expr _left, Token _op) : left(std::move(_left)), op(std::move(_op)) {}
};

// Grouping operations to override precedence: (4 + 5) * 8
struct Grouping {
    Expr expression;

    Grouping(Expr _exp) : expression(std::move(_exp)) {}
};

// Variable assignment: a = 5
struct Assignment {
    Token name;
    Expr value;

    Assignment(Expr _value, Token _name) : name(std::move(_name)), value(std::move(_value)) {}
};

// C Array Declaration a[10];
struct CArray {
    std::vector<CValue> elements;
    
    CArray(std::vector<CValue> elements) : elements(std::move(elements)) {}
};

// C Array Literal {1, 2, 3, 4}
struct ArrayLiteral {
    std::vector<Expr> elements;

    ArrayLiteral(std::vector<Expr> elements) : elements(std::move(elements)) {}
};

// Array Get x = a[0]
struct ArrayGet {
    Expr left;
    Token bracket;
    Expr index;

    ArrayGet(Expr left, Token bracket, Expr index) : left(std::move(left)), bracket(std::move(bracket)), index(std::move(index)) {}
};

// Array Set a[0] = x
struct ArraySet {
    Expr left;
    Token bracket;
    Expr index;
    Expr value;

    ArraySet(Expr left, Token bracket, Expr index, Expr value) : left(std::move(left)), bracket(std::move(bracket)), index(std::move(index)), value(std::move(value)) {}
};

// Function call
struct Call {
    Expr callee;
    Token paren;
    std::vector<Expr> arguments;

    Call(Expr callee, Token paren, std::vector<Expr> arguments) : callee(std::move(callee)), paren(std::move(paren)), arguments(std::move(arguments)) {}
};

// Struct get
struct StructGet {
    Expr object;
    Token name;

    StructGet(Expr object, Token name) : object(std::move(object)), name(std::move(name)) {}
};

// Struct set
struct StructSet {
    Expr object;
    Token name;
    Expr value;

    StructSet(Expr object, Token name, Expr value) : object(std::move(object)), name(std::move(name)), value(std::move(value)) {}
};

// Pointer
struct Reference {
    Expr pointer;
    Expr value;

    Reference(Expr pointer, Expr value) : pointer(std::move(pointer)), value(std::move(value)) {}
};

// Type casting
struct Cast {
    Token type;
    bool ptr = false;
    Expr value;

    Cast(Token type, bool ptr, Expr value) : type(std::move(type)), ptr(ptr), value(std::move(value)) {}
};