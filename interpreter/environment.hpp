#pragma once
#include <string_view>
#include <unordered_map>
#include <stdexcept>
#include "expr.hpp"
#include "memory.hpp"
#include "native.hpp"
#include <iostream> 

class RuntimeError : public std::runtime_error {
    public:
    const Token& token;

    RuntimeError(const Token& token, std::string_view message) : std::runtime_error(message.data()), token(token) {
        std::cerr << "[C++ Parser X-Ray] " << message << std::endl; 
    }
};

// Manages variable bindings and scopes during execution
class Environment {
    Environment* enclosing; // Pointer to parent scope
    Memory& memory;
    std::string_view source;
    std::unordered_map<std::string_view, int> addresses; // Variable storage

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
        CValue get(const std::string& name);

        // Retrieve a variable's value (by address)
        int getAddress(Token name);

        // Global environment constructor (unenclosed)
        explicit Environment(Memory& memory, std::string_view source) : enclosing(nullptr), memory(memory), source(source) {
            // WASM native function definitions in global environment
            define("mine", std::make_shared<NativeMineFunction>());
            define("scan", std::make_shared<NativeScanFunction>());
        }

        // Local environment constructor (enclosed by parent `enclosing`)
        explicit Environment(Environment* enclosing) : enclosing(enclosing), memory(enclosing->memory), source(enclosing->source) {}
};