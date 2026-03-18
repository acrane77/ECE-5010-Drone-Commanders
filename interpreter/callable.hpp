#pragma once
#include <vector>
#include <string>
#include <string_view>
#include <memory>        
#include <unordered_map> 
#include "token.hpp"
#include "expr.hpp"

class Interpreter; 
class Environment;
class Function;
class Struct;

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

class CStruct : public Callable, public std::enable_shared_from_this<CStruct> {
    std::string_view name;
    Struct* declaration;
    std::string_view source;

    public:
    std::string toString();
    int arity() override;
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;

    CStruct(std::string_view name, Struct* declaration, std::string_view source) : name(name), declaration(declaration), source(source) {}
};

class CInstance {
    std::shared_ptr<CStruct> st;
    std::string_view source;
    std::unordered_map<std::string_view, CValue> values;

    std::string_view getLexeme(Token token) const;

    public:
    CValue get(Token name);
    void set(Token name, CValue value);
    void setNative(std::string_view name, CValue value);
    void define(Token name, CValue value);

    CInstance(std::shared_ptr<CStruct> st, std::string_view source) : st(std::move(st)), source(source) {}
};