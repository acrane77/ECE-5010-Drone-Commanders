#pragma once
#include <string>
#include <variant>
#include <sstream>
#include "expr.hpp"

struct Expression;
struct Declaration;
struct Block;
struct If;
struct While;
struct Break;
struct Continue;
struct Function;
struct Return;
struct Struct;

// Visitor pattern for Expr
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

    R operator()(const std::unique_ptr<Logical>& expr) {
        return static_cast<T*>(this)->visitLogical(expr);
    }

    R operator()(const std::unique_ptr<Ternary>& expr) {
        return static_cast<T*>(this)->visitTernary(expr);
    }

    R operator()(const std::unique_ptr<ArrayLiteral>& expr) {
        return static_cast<T*>(this)->visitArrayLiteral(expr);
    }

    R operator()(const std::unique_ptr<ArrayGet>& expr) {
        return static_cast<T*>(this)->visitArrayGet(expr);
    }

    R operator()(const std::unique_ptr<ArraySet>& expr) {
        return static_cast<T*>(this)->visitArraySet(expr);
    }

    R operator()(const std::unique_ptr<Call>& expr) {
        return static_cast<T*>(this)->visitCall(expr);
    }

    R operator()(const std::unique_ptr<StructGet>& expr) {
        return static_cast<T*>(this)->visitStructGet(expr);
    }

    R operator()(const std::unique_ptr<StructSet>& expr) {
        return static_cast<T*>(this)->visitStructSet(expr);
    }

    R operator()(const std::unique_ptr<Reference>& expr) {
        return static_cast<T*>(this)->visitReference(expr);
    }

    R operator()(const std::unique_ptr<Cast>& expr) {
        return static_cast<T*>(this)->visitCast(expr);
    }

    R operator()(const Variable& expr) {
        return static_cast<T*>(this)->visitVariable(expr);
    }

    R operator()(const Literal& expr) {
        return static_cast<T*>(this)->visitLiteral(expr);
    }
};

// Visitor pattern for Statement
struct StatementVisitor {
    virtual ~StatementVisitor() = default;
    virtual void visit(Expression& stmt) = 0;
    virtual void visit(Declaration& stmt) = 0;
    virtual void visit(Block& stmt) = 0;
    virtual void visit(If& stmt) = 0;
    virtual void visit(While& stmt) = 0;
    virtual void visit(Break& stmt) = 0;
    virtual void visit(Continue& stmt) = 0;
    virtual void visit(Function& stmt) = 0;
    virtual void visit(Return& stmt) = 0;
    virtual void visit(Struct& stmt) = 0;
    virtual void visit(Reference& stmt) = 0;
};

// Visitor pattern for CValue
// Feel free to update for better testing
struct CValueVisitor {
    // Strings
    std::string operator()(const std::string& s) const { 
        return s; 
    }

    // Bools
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
    
    // Array
    std::string operator()(const std::shared_ptr<CArray>& arr) const {
        return "[array]";
    }

    // Functions
    std::string operator()(const std::shared_ptr<Callable>& c) const {
        return "<fn>";
    }

    // Structs
    std::string operator()(const std::shared_ptr<CInstance>& i) const {
        return "{struct}";
    }

    // Pointers
    std::string operator()(const CPointer& p) const {
        return "(ptr)";
    }
};

// Helper to stringify CValue
inline std::string stringify(const CValue& value) {
    return std::visit(CValueVisitor{}, value);
}