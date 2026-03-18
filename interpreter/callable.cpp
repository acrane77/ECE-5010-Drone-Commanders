#include "callable.hpp"
#include "environment.hpp"
#include "interpreter.hpp"

int CFunction::arity() {
    return declaration->params.size();
}

CValue CFunction::call(Interpreter& interpreter, const std::vector<CValue>& arguments) {
    // Create a new local environment for the function call
    auto environment = std::make_shared<Environment>(enclosure.get());

    // Define each passed argument in the new local environment
    for (size_t i = 0; i < declaration->params.size(); i++) {
        environment->define(declaration->params[i].name, arguments[i]);
    }

    // Execute the functions body
    interpreter.executeBlock(declaration->body, environment);
    CValue returnValue = 0;

    // Catch the return signal and pass the value back to the caller
    if (interpreter.currentState == State::RETURN) {
        returnValue = interpreter.returnValue;
        interpreter.currentState = State::NORMAL; // Reset state
    }

    return returnValue;
}

int CStruct::arity() {
    return declaration->data.size();
}

CValue CStruct::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    auto instance = std::make_shared<CInstance>(shared_from_this(), source);

    for (size_t i = 0; i < declaration->data.size(); i++) {
        Declaration* decl = static_cast<Declaration*>(declaration->data[i].get());

        Token t = decl->variableToken;
        instance->define(t, args[i]);
    }

    return instance;
}

CValue CInstance::get(Token name) {
    std::string_view lexeme = getLexeme(name);

    if (values.count(lexeme)) {
        return values.at(lexeme);
    }

    throw RuntimeError(name, "Undefined property '" + std::string(lexeme) + "' on struct instance.");
}

void CInstance::set(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);

    if (values.count(lexeme)) values[lexeme] = value;
    else throw RuntimeError(name, "Undefined property '" + std::string(lexeme) + "' on struct instance.");
}

void CInstance::setNative(std::string_view name, CValue value) {
    values[name] = value;
}

void CInstance::define(Token name, CValue value) {
    std::string_view lexeme = getLexeme(name);
    values[lexeme] = value;
}

std::string CStruct::toString() {
    return std::string(name);
}

std::string_view CInstance::getLexeme(Token token) const {
    return source.substr(token.start, token.length);
}