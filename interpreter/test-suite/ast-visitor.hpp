#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <variant>
#include "visitor.hpp"

struct AstPrinter : public ExprVisitor<AstPrinter, std::string> {
    std::string_view source; 
    explicit AstPrinter(std::string_view s) : source(s) {}
    
    std::string visitBinary(const std::unique_ptr<Binary> &b);
    std::string visitUnaryPrefix(const std::unique_ptr<UnaryPrefix>& u);   
    std::string visitUnaryPostfix(const std::unique_ptr<UnaryPostfix>& u);  
    std::string visitGrouping(const std::unique_ptr<Grouping>& g);
    std::string visitAssignment(const std::unique_ptr<Assignment>& a);
    std::string visitLogical(const std::unique_ptr<Logical>& l);
    std::string visitTernary(const std::unique_ptr<Ternary>& t);
    std::string visitVariable(const Variable& v);
    std::string visitLiteral(const Literal& l);

    std::string getLexeme(const Token& t);
};