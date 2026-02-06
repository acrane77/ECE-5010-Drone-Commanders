#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <variant>
#include "expr.hpp"

struct AstPrinter {
    std::string_view source; 

    std::string operator()(const std::unique_ptr<Binary>& b);
    std::string operator()(const std::unique_ptr<UnaryPrefix>& u);   
    std::string operator()(const std::unique_ptr<UnaryPostfix>& u);  
    std::string operator()(const std::unique_ptr<Grouping>& g);
    std::string operator()(const std::unique_ptr<Assignment>& a);
    std::string operator()(const Variable& v);
    std::string operator()(const Literal& l);

    std::string getLexeme(const Token& t);
};