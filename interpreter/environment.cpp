#include "environment.hpp"

void Environment::define(std::string_view name, CValue value) {
    values[name] = value;
}

void Environment::define(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    // C doesn't allow re-defining variables in the same scope
    if (values.count(lexeme)) {
        throw RuntimeError(name, "Redefinition of variable '" + std::string(lexeme) + "'.");
    }

    values[lexeme] = value;
}

void Environment::assign(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    // Check if the variable exists in the current scope
    if (values.count(lexeme)) {
        values[lexeme] = value;
        return;
    }
    
    // Recursively check if the variable exists in an outer scope
    if (enclosing != nullptr) {
        enclosing->assign(name, value);
        return;
    }

    // Variable wasn't declared in this scope
    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

CValue Environment::get(Token name) {
    std::string_view lexeme = getLexeme(name);

    // Look for variable in current scope
    if (values.count(lexeme)) {
        return values.at(lexeme);
    }

    // Recursively check for variable in outer scopes
    if (enclosing != nullptr) {
        return enclosing->get(name);
    }

    // Variable wasn't found in this scope
    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

std::string_view Environment::getLexeme(Token token) const {
    return source.substr(token.start, token.length);
}