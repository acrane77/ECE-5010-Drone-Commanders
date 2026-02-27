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
    
    // Visit Binary node
    std::string visitBinary(const std::unique_ptr<Binary> &b);
    // Visit Unary (prefix) node
    std::string visitUnaryPrefix(const std::unique_ptr<UnaryPrefix>& u);   
    // Visit Unary (postfix) node
    std::string visitUnaryPostfix(const std::unique_ptr<UnaryPostfix>& u);  
    // Visit Grouping node
    std::string visitGrouping(const std::unique_ptr<Grouping>& g);
    // Visit Assignment node
    std::string visitAssignment(const std::unique_ptr<Assignment>& a);
    // Vist Logical node
    std::string visitLogical(const std::unique_ptr<Logical>& l);
    // Visit Ternary node
    std::string visitTernary(const std::unique_ptr<Ternary>& t);
    // Visit Variable node
    std::string visitVariable(const Variable& v);
    // Visit Literal node
    std::string visitLiteral(const Literal& l);
    // Visit ArrayLiteral node
    std::string visitArrayLiteral(const std::unique_ptr<ArrayLiteral>& arr);
    // Visit ArrayGet node
    std::string visitArrayGet(const std::unique_ptr<ArrayGet>& ag);
    // Visit ArraySet node
    std::string visitArraySet(const std::unique_ptr<ArraySet>& as);
    // Visit Call node
    std::string visitCall(const std::unique_ptr<Call>& c);

    std::string visitStructGet(const std::unique_ptr<StructGet>& sg);

    std::string visitStructSet(const std::unique_ptr<StructSet>& ss);

    // Helper to get Token's lexeme
    std::string getLexeme(const Token& t);
};