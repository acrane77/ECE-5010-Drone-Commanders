#include "interpreter.hpp"

void Interpreter::interpret(const Expr& expr) {
    try {
        CValue value = evaluate(expr);
        std::cout << stringify(value) << "\n";
    }
    catch (const RuntimeError& e) {
        std::cerr << "[line " << e.token.pos.line << "] " << e.what() << "\n";
    }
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
    throw RuntimeError(expr->name, "Temp");
}

CValue Interpreter::operator()(const std::unique_ptr<UnaryPostfix>& expr) { 
    throw RuntimeError(expr->op, "Temp");
}

CValue Interpreter::operator()(const Variable& expr) { 
    throw RuntimeError(expr.name, "Temp");    
}
