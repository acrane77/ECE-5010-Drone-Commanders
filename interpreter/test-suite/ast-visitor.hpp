#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <variant>
#include "visitor.hpp"

// Helper struct to print AST for testing
struct AstPrinter : public ExprVisitor<AstPrinter, std::string> {
    // Source code as a string_view
    std::string_view source; 
    explicit AstPrinter(std::string_view s) : source(s) {}
    
    // Expr node visitors
    std::string visitBinary(const std::unique_ptr<Binary> &b);
    std::string visitUnaryPrefix(const std::unique_ptr<UnaryPrefix>& u);   
    std::string visitUnaryPostfix(const std::unique_ptr<UnaryPostfix>& u);  
    std::string visitGrouping(const std::unique_ptr<Grouping>& g);
    std::string visitAssignment(const std::unique_ptr<Assignment>& a);
    std::string visitLogical(const std::unique_ptr<Logical>& l);
    std::string visitTernary(const std::unique_ptr<Ternary>& t);
    std::string visitVariable(const Variable& v);
    std::string visitLiteral(const Literal& l);
    std::string visitArrayLiteral(const std::unique_ptr<ArrayLiteral>& arr);
    std::string visitArrayGet(const std::unique_ptr<ArrayGet>& ag);
    std::string visitArraySet(const std::unique_ptr<ArraySet>& as);
    std::string visitCall(const std::unique_ptr<Call>& c);
    std::string visitStructGet(const std::unique_ptr<StructGet>& sg);
    std::string visitStructSet(const std::unique_ptr<StructSet>& ss);
    std::string visitReference(const std::unique_ptr<Reference>& r);
    std::string visitCast(const std::unique_ptr<Cast>& c);

    // Helper to get Token's lexeme
    std::string getLexeme(const Token& t);
};