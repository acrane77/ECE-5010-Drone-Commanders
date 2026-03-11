#pragma once
#include <string_view>
#include <unordered_map>
#include <stdexcept>
#include "expr.hpp"

// Custom exception thrown when an error occurs 
class RuntimeError : public std::runtime_error {
    public:
    const Token& token; // Token that caused the error

    RuntimeError(const Token& token, std::string_view message) : std::runtime_error(message.data()), token(token) {}
};

// Manages variable bindings and scopes during execution
class Environment {
    Environment* enclosing; // Pointer to parent scope
    std::string_view source;
    std::unordered_map<std::string_view, CValue> values; // Variable storage

    // Helper method to get the lexeme of a Token
    std::string_view getLexeme(Token token) const;

    public:
        // Defines a new variable using name
        void define(std::string_view name, CValue value);

        // Defines a newly declared variable in the current scope
        void define(Token name, CValue value);

        // Updates an existing variable's value
        void assign(Token name, CValue value);

        // Retrieve a variable's value
        CValue get(Token name);

        // Global environment constructor (unenclosed)
        explicit Environment(std::string_view source) : enclosing(nullptr), source(source) {}

        // Local environment constructor (enclosed by parent `enclosing`)
        explicit Environment(Environment* enclosing) : enclosing(enclosing), source(enclosing->source) {}
};