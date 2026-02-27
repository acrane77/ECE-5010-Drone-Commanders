#pragma once
#include <vector>
#include <string>
#include "interpreter.hpp"

// Base class for any callable entity in the language (functions)
class Callable {
    public:
    virtual ~Callable() = default;

    // Returns the number of arguments this callable expects
    virtual int arity() = 0;

    // Executes the callable with the arguments and returns the result
    virtual CValue call(Interpreter& interpreter, const std::vector<CValue>& args) = 0;
};

// Represents a user defined function declared in source
class CFunction : public Callable {
    Function* declaration; // The AST node representing the function's declaration.
    std::shared_ptr<Environment> enclosure; // The scope where the function was defined

    public:
    int arity() override;
    CValue call(Interpreter& interpreter, const std::vector<CValue>& arguments) override;

    // Constructor
    CFunction(Function* declaration, std::shared_ptr<Environment> enclosure) : declaration(declaration), enclosure(std::move(enclosure)) {}
};