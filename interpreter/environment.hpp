#include <string_view>
#include <unordered_map>
#include <stdexcept>
#include "expr.hpp"

class RuntimeError : public std::runtime_error {
    public:
    const Token& token;

    RuntimeError(const Token& token, std::string_view message) : std::runtime_error(message.data()), token(token) {}
};

class Environment {
    Environment* enclosing;
    std::string_view source;
    std::unordered_map<std::string_view, CValue> values;

    std::string_view getLexeme(Token token) const;

    public:
        void define(std::string_view name, CValue value);
        void define(Token name, CValue value);
        void assign(Token name, CValue value);
        CValue get(Token name);

        explicit Environment(std::string_view source) : enclosing(nullptr), source(source) {}
        explicit Environment(Environment* enclosing) : enclosing(enclosing), source(enclosing->source) {}
};