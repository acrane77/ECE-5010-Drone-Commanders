#include "environment.hpp"

void Environment::define(std::string_view name, CValue value) {
    int address = memory.allocate(value);
    addresses[name] = address;
}

void Environment::define(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    // C doesn't allow re-defining variables in the same scope
    if (addresses.count(lexeme)) {
        throw RuntimeError(name, "Redefinition of variable '" + std::string(lexeme) + "'.");
    }

    int address = memory.allocate(value);
    addresses[lexeme] = address;
}

void Environment::assign(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    // Check if the variable exists in the current scope
    if (addresses.count(lexeme)) {
        memory.write(addresses[lexeme], value);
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
    if (addresses.count(lexeme)) {
        return memory.read(addresses[lexeme]);
    }

    // Recursively check for variable in outer scopes
    if (enclosing != nullptr) {
        return enclosing->get(name);
    }

    // Variable wasn't found in this scope
    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

CValue Environment::get(const std::string& name) {
    if (addresses.count(name)) {
        return memory.read(addresses[name]);
    }

    if (enclosing != nullptr) {
        return enclosing->get(name);
    }
    
    std::cerr << "Undefined variable/function: " << name << std::endl;
    throw std::runtime_error("Undefined variable or function '" + name + "'.");
}

int Environment::getAddress(Token name) {
    std::string_view lexeme = getLexeme(name);

    // Look for variable in current scope
    if (addresses.count(lexeme)) {
        return addresses[lexeme];
    }

    // Recursively check for variable in outer scopes
    if (enclosing != nullptr) {
        return enclosing->getAddress(name);
    }

    // Variable wasn't found
    throw RuntimeError(name, "Undefined variable '" + std::string(lexeme) + "'.");
}

std::string_view Environment::getLexeme(Token token) const {
    return source.substr(token.start, token.length);
}