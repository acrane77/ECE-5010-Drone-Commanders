#pragma once
#include <string>
#include <variant>
#include <sstream>
#include "expr.hpp"

// T = The implementation class (e.g., Interpreter, AstPrinter)
// R = The return type (e.g., CValue, std::string)
template <typename T, typename R = void>
struct ExprVisitor {
    R operator()(const std::unique_ptr<Binary>& expr) {
        return static_cast<T*>(this)->visitBinary(expr);
    }
    
    R operator()(const std::unique_ptr<UnaryPrefix>& expr) {
        return static_cast<T*>(this)->visitUnaryPrefix(expr);
    }
    
    R operator()(const std::unique_ptr<UnaryPostfix>& expr) {
        return static_cast<T*>(this)->visitUnaryPostfix(expr);
    }

    R operator()(const std::unique_ptr<Grouping>& expr) {
        return static_cast<T*>(this)->visitGrouping(expr);
    }
    
    R operator()(const std::unique_ptr<Assignment>& expr) {
        return static_cast<T*>(this)->visitAssignment(expr);
    }

    R operator()(const Variable& expr) {
        return static_cast<T*>(this)->visitVariable(expr);
    }

    R operator()(const Literal& expr) {
        return static_cast<T*>(this)->visitLiteral(expr);
    }
};

// A reusable visitor for converting CValue to string
struct CValueVisitor {
    // Strings
    std::string operator()(const std::string& s) const { 
        return s; 
    }

    // Bools: "true"/"false"
    std::string operator()(bool b) const { 
        return b ? "true" : "false"; 
    }

    // Chars
    std::string operator()(char c) const { 
        return std::string(1, c); 
    }

    // Integers
    std::string operator()(int i) const { 
        return std::to_string(i); 
    }

    // Floats
    std::string operator()(float f) const {
        std::string text = std::to_string(f);
        text.erase(text.find_last_not_of('0') + 1, std::string::npos);
        if (text.back() == '.') text.pop_back();
        return text;
    }    
};

inline std::string stringify(const CValue& value) {
    return std::visit(CValueVisitor{}, value);
}