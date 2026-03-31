#pragma once
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
#include "expr.hpp"
#include "memory.hpp"
#include "native.hpp"

class RuntimeError : public std::runtime_error {
    public:
    const Token& token;

    RuntimeError(const Token& token, std::string_view message) : std::runtime_error(message.data()), token(token) {}
};

// Manages variable bindings and scopes during execution
class Environment {
    Environment* enclosing; // Pointer to parent scope
    Memory& memory;
    std::string_view source;
    std::unordered_map<std::string_view, int> addresses; // Variable storage
    std::unordered_set<std::string_view> constants;

    // Helper method to get the lexeme of a Token
    std::string_view getLexeme(Token token) const;

    public:
        // Defines a new variable using name
        void define(std::string_view name, CValue value, bool isConst=false);

        // Defines a newly declared variable in the current scope
        void define(Token name, CValue value, bool isConst=false);

        // Updates an existing variable's value
        void assign(Token name, CValue value);

        // Retrieve a variable's value
        CValue get(Token name);
        CValue get(const std::string& name);

        // Retrieve a variable's value (by address)
        int getAddress(Token name);

        // Force write to value in memory (not const safe)
        void force(std::string_view name, CValue value);

        // Returns if the struct is constant or not
        bool isConst(std::string_view name) const;

        // Global environment constructor (unenclosed)
        explicit Environment(Memory& memory, std::string_view source) : enclosing(nullptr), memory(memory), source(source) {
            // Native function definitions in global environment
            define("mine", std::make_shared<NativeMineFunction>());
            define("scan", std::make_shared<NativeScanFunction>());
            define("printf", std::make_shared<NativePrintfFunction>());
            define("move", std::make_shared<NativeMoveFunction>());
            define("stop", std::make_shared<NativeStopFunction>());
            define("is_moving", std::make_shared<NativeIsMovingFunction>());
            define("cargo", std::make_shared<NativeCargoFunction>());
            define("get_cargo_amount", std::make_shared<NativeGetCargoAmountFunction>());
            define("drop_cargo", std::make_shared<NativeDropCargoFunction>());
            define("fire_cannon",  std::make_shared<NativeFireCannonFunction>());
            define("fire_missile", std::make_shared<NativeFireMissileFunction>());
            define("get_power", std::make_shared<NativeGetPowerFunction>());
            define("follow", std::make_shared<NativeFollowFunction>());
            define("is_following", std::make_shared<NativeIsFollowingFunction>());
        }

        // Local environment constructor (enclosed by parent `enclosing`)
        explicit Environment(Environment* enclosing) : enclosing(enclosing), memory(enclosing->memory), source(enclosing->source) {}
};