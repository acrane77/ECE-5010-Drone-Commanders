#include "interpreter.hpp"

void Interpreter::interpret(std::vector<std::unique_ptr<Statement>>& statements)  {
    try {
        for (const auto& statement : statements) {
            execute(*statement);
        }
    } 
    catch (const RuntimeError& e) {
        std::cerr << "[line " << e.token.pos.line << "] " << e.what() << "\n";
    }
}

void Interpreter::execute(Statement& stmt) {
    stmt.accept(*this);
}

void Interpreter::executeBlock(std::vector<std::unique_ptr<Statement>>& statements, std::shared_ptr<Environment> env) {
    std::shared_ptr<Environment> previous = this->environment;
    
    try {
        this->environment = env;
        for (auto& statement : statements) {
            execute(*statement);

            if (currentState != State::NORMAL) {
                break;
            }
        }
        this->environment = previous;
    } 
    catch (...) {
        this->environment = previous;
        throw;
    }

    this->environment = previous;
}

void Interpreter::visit(Expression& stmt) {
    evaluate(stmt.expr);
}

void Interpreter::visit(Declaration& stmt) {
    CValue value;

    if (stmt.isArray) {
        int size = -1;

        if (stmt.arraySize) {
            CValue sizeValue = evaluate(*stmt.arraySize);

            if (!std::holds_alternative<int>(sizeValue)) {
                throw RuntimeError(stmt.variableToken, "Array size must be an integer.");
            }
            size = std::get<int>(sizeValue);

            if (size <= 0) {
                throw RuntimeError(stmt.variableToken, "Array size must be positive.");
            }
        }

        std::vector<CValue> elements;

        if (stmt.init) {
            CValue initValue = evaluate(*stmt.init);
            if (!std::holds_alternative<std::shared_ptr<CArray>>(initValue)) {
                throw RuntimeError(stmt.variableToken, "Array must be initialized with an array literal { }.");
            }
            elements = std::get<std::shared_ptr<CArray>>(initValue)->elements;
        }

        if (size != -1) {
            if (elements.size() > size) {
                throw RuntimeError(stmt.variableToken, "Too many elements for array size.");
            }

            // Pad array with default values based on type
            while (elements.size() < size) {
                if (stmt.typeToken.type == TokenType::FLOAT) elements.push_back(0.0f);
                else if (stmt.typeToken.type == TokenType::BOOL) elements.push_back(false);
                else elements.push_back(0); 
            }
        } else {
            if (!stmt.init) {
                throw RuntimeError(stmt.variableToken, "Array size is missing or uninitialized.");
            }
        }

        value = std::make_shared<CArray>(std::move(elements));
    }
    else {
        if (stmt.init) {
            value = evaluate(*stmt.init);
        }
        else {
            if (stmt.typeToken.type == TokenType::FLOAT) value = 0.0f;
            else if (stmt.typeToken.type == TokenType::BOOL) value = false;
            else value = 0;
        }
    }

    environment->define(stmt.variableToken, value);
}

void Interpreter::visit(Block& stmt) {
    auto blockEnv = std::make_shared<Environment>(environment.get());
    executeBlock(stmt.statements, blockEnv);
}

void Interpreter::visit(If& stmt) {
    CValue condition = evaluate(stmt.condition);

    if (isTruthy(condition)) {
        execute(*stmt.thenBranch);
    }
    else if (stmt.elseBranch != nullptr) {
        execute(*stmt.elseBranch);
    }
}

void Interpreter::visit(While& stmt) {
    while (isTruthy(evaluate(stmt.condition))) {
        execute(*stmt.body);

        if (currentState == State::BREAK) {
            currentState = State::NORMAL;
            break;
        }

        if (currentState == State::CONTINUE) {
            currentState = State::NORMAL;
        }

        if (stmt.increment != nullptr) {
            execute(*stmt.increment);
        }
    }
}

void Interpreter::visit(Break& stmt) {
    currentState = State::BREAK;
}

void Interpreter::visit(Continue& stmt) {
    currentState = State::CONTINUE;
}

CValue Interpreter::operator()(const Literal& expr) {
    return expr.value;
}

CValue Interpreter::operator()(const std::unique_ptr<Grouping>& expr) {
    return evaluate(expr->expression);
}

CValue Interpreter::operator()(const std::unique_ptr<UnaryPrefix>& expr) {
    CValue right = evaluate(expr->right);

    switch (expr->op.type) {
        case TokenType::NOT: return !isTruthy(right);
        case TokenType::MINUS:
            if (std::holds_alternative<int>(right)) return -std::get<int>(right);
            if (std::holds_alternative<float>(right)) return -std::get<float>(right);
            throw RuntimeError(expr->op, "Invalid type");

        case TokenType::SIZEOF: {
            if (std::holds_alternative<std::shared_ptr<CArray>>(right)) {
                auto arrPtr = std::get<std::shared_ptr<CArray>>(right);
                return static_cast<int>(arrPtr->elements.size());
            }

            else if (std::holds_alternative<std::string>(right)) {
                return static_cast<int>(std::get<std::string>(right).length());
            }
            
            return 1;
        }
    }
    throw RuntimeError(expr->op, "Unknown unary operation");
}

CValue Interpreter::operator()(const std::unique_ptr<Binary>& expr) {
    CValue left = evaluate(expr->left);
    CValue right = evaluate(expr->right);
    TokenType op = expr->op.type;

    if (op == TokenType::EQUAL_EQUAL) return left == right;
    if (op == TokenType::NOT_EQUAL) return left != right;

    if (op == TokenType::PERCENT) {
        if (std::holds_alternative<int>(left) && std::holds_alternative<int>(right)) {
            int rightVal = std::get<int>(right);
            if (rightVal == 0) throw RuntimeError(expr->op, "Modulation by zero.");
            return std::get<int>(left) % rightVal;
        }
        throw RuntimeError(expr->op, "Operands for modulo must be integers.");
    }

    if (!(std::holds_alternative<int>(left) || std::holds_alternative<float>(left)) || !(std::holds_alternative<int>(right) || std::holds_alternative<float>(right))) {
        throw RuntimeError(expr->op, "Operands must be numbers");
    }

    auto toFloat = [](const CValue &v) -> float {
        if (std::holds_alternative<int>(v)) return (float)std::get<int>(v);
        return std::get<float>(v);
    };

    if (std::holds_alternative<int>(left) && std::holds_alternative<int>(right)) {
        int l = std::get<int>(left);
        int r = std::get<int>(right);

        switch (op) {
            case TokenType::PLUS: return l + r;
            case TokenType::MINUS: return l - r;
            case TokenType::STAR: return l * r;
            case TokenType::SLASH:
                if (r == 0) throw RuntimeError(expr->op, "Division by zero");
                return l / r;
            
            case TokenType::GREATER_THAN: return l > r;
            case TokenType::GREATER_EQUAL: return l >= r;
            case TokenType::LESS_THAN: return l < r;
            case TokenType::LESS_EQUAL: return l <= r;
        }
    }

    float l = toFloat(left);
    float r = toFloat(right);

    switch (op) {
        case TokenType::PLUS: return l + r;
        case TokenType::MINUS: return l - r;
        case TokenType::STAR: return l * r;
        case TokenType::SLASH:
            if (r == 0) throw RuntimeError(expr->op, "Division by zero.");
            return l / r;
        
            case TokenType::GREATER_THAN: return l > r;
            case TokenType::GREATER_EQUAL: return l >= r;
            case TokenType::LESS_THAN: return l < r;
            case TokenType::LESS_EQUAL: return l <= r;
    }

    throw RuntimeError(expr->op, "Unknown Token");
}

CValue Interpreter::operator()(const std::unique_ptr<Ternary>& expr) {
    CValue condition = evaluate(expr->condition);

    if (isTruthy(condition)) {
        return evaluate(expr->thenExpr);
    }
    else {
        return evaluate(expr->elseExpr);
    }
}

CValue Interpreter::operator()(const std::unique_ptr<Logical>& expr) {
    CValue left = evaluate(expr->left);

    if (expr->op.type == TokenType::OR) {
        // TokenType::OR => left is true, statement is true
        if (isTruthy(left)) return left;
    }
    else {
        // TokenType::AND => left is false, statment is false
        if (!isTruthy(left)) return left;
    }

    // If left is false (or) or left is true (and) we must check right.
    return evaluate(expr->right);
}

CValue Interpreter::evaluate(const Expr& expr) {
    return std::visit(*this, expr);
}

bool Interpreter::isTruthy(const CValue& val) {
    if (std::holds_alternative<bool>(val)) return std::get<bool>(val);
    if (std::holds_alternative<int>(val)) return std::get<int>(val) != 0;
    if (std::holds_alternative<float>(val)) return std::get<float>(val) != 0.0f;
    if (std::holds_alternative<char>(val)) return std::get<char>(val) != '\0';
    
    return true;
}
   
CValue Interpreter::operator()(const std::unique_ptr<Assignment>& expr) { 
    CValue value = evaluate(expr->value);
    
    try {
        // Save it to the environment using expr->name
        environment->assign(expr->name, value);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(expr->name, e.what());
    }
    
    return value;
}

CValue Interpreter::operator()(const std::unique_ptr<UnaryPostfix>& expr) { 
    // Ensure the left side is actually a variable
    // We use std::get_if to safely check the variant type
    const Variable* var = std::get_if<Variable>(&expr->left);
    if (!var) {
        throw RuntimeError(expr->op, "Invalid assignment target. Postfix operator requires a variable.");
    }

    // Fetch the current value from the environment
    CValue oldValue;
    try {
        oldValue = environment->get(var->name);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(var->name, e.what());
    }

    // Calculate the new value
    CValue newValue;
    if (std::holds_alternative<int>(oldValue)) {
        int v = std::get<int>(oldValue);
        newValue = (expr->op.type == TokenType::INCREMENT) ? (v + 1) : (v - 1);
    } 
    else if (std::holds_alternative<float>(oldValue)) {
        float v = std::get<float>(oldValue);
        newValue = (expr->op.type == TokenType::INCREMENT) ? (v + 1.0f) : (v - 1.0f);
    } 
    else {
        throw RuntimeError(expr->op, "Postfix operator ++/-- requires a numeric variable.");
    }

    // Save the new value back to the environment
    try {
        environment->assign(var->name, newValue);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(var->name, e.what());
    }

    // Return the old value
    return oldValue;
}

CValue Interpreter::operator()(const std::unique_ptr<ArrayLiteral>& expr) {
    std::vector<CValue> elements;
    for (const auto& element : expr->elements) {
        elements.push_back(evaluate(element));
    }

    return std::make_shared<CArray>(std::move(elements));
}

CValue Interpreter::operator()(const std::unique_ptr<ArrayGet>& expr) {
    CValue left = evaluate(expr->left);
    CValue index = evaluate(expr->index);

    if (!std::holds_alternative<std::shared_ptr<CArray>>(left)) {
        throw RuntimeError(expr->bracket, "Only arrays can be subscripted.");
    }

    if (!std::holds_alternative<int>(index)) {
        throw RuntimeError(expr->bracket, "Array index must be an integer.");
    }

    auto arrayPtr = std::get<std::shared_ptr<CArray>>(left);
    int i = std::get<int>(index);

    if (i < 0 || i >= arrayPtr->elements.size()) {
        throw RuntimeError(expr->bracket, "Array index out of bounds.");
    }

    return arrayPtr->elements[i];
}

CValue Interpreter::operator()(const std::unique_ptr<ArraySet>& expr) {
    CValue left = evaluate(expr->left);
    CValue index = evaluate(expr->index);

    if (!std::holds_alternative<std::shared_ptr<CArray>>(left)) {
        throw RuntimeError(expr->bracket, "Only arrays can be subscripted.");
    }

    if (!std::holds_alternative<int>(index)) {
        throw RuntimeError(expr->bracket, "Array index must be an integer.");
    }

    auto arrayPtr = std::get<std::shared_ptr<CArray>>(left);
    int i = std::get<int>(index);

    if (i < 0 || i >= arrayPtr->elements.size()) {
        throw RuntimeError(expr->bracket, "Array index out of bounds.");
    }

    CValue value = evaluate(expr->value);
    arrayPtr->elements[i] = value;

    return value;
}

CValue Interpreter::operator()(const Variable& expr) { 
    try {
        return environment->get(expr.name);
    } 
    catch (const std::runtime_error& e) {
        throw RuntimeError(expr.name, e.what());
    }
}
