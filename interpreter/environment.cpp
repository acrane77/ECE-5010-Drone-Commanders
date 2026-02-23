#include "environment.hpp"

void Environment::define(std::string_view name, CValue value) {
    values[name] = value;
}

void Environment::define(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    if (values.count(lexeme)) {
        throw RuntimeError(name, "Redefinition of variable '" + std::string(lexeme) + "'.");
    }

    values[lexeme] = value;
}

void Environment::assign(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    if (values.count(lexeme)) {
        values[lexeme] = value;
        return;
    }
    
    if (enclosing != nullptr) {
        enclosing->assign(name, value);
        return;
    }

    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

CValue Environment::get(Token name) {
    std::string_view lexeme = getLexeme(name);

    if (values.count(lexeme)) {
        return values.at(lexeme);
    }

    if (enclosing != nullptr) {
        return enclosing->get(name);
    }

    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

std::string_view Environment::getLexeme(Token token) const {
    return source.substr(token.start, token.length);
}