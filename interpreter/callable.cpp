#include "callable.hpp"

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