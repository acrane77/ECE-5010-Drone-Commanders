#include "ast-visitor.hpp"

std::string AstPrinter::operator()(const std::unique_ptr<Binary>& b) {
    return "(" + getLexeme(b->op) + " " + std::visit(*this, b->left) + " " + std::visit(*this, b->right) + ")";
}

std::string AstPrinter::operator()(const std::unique_ptr<UnaryPrefix>& u) {
    return "(" + getLexeme(u->op) + " " + std::visit(*this, u->right) + ")";
}

std::string AstPrinter::operator()(const std::unique_ptr<UnaryPostfix>& u) {
    return "(postfix " + getLexeme(u->op) + " " + std::visit(*this, u->left) + ")";
}

std::string AstPrinter::operator()(const std::unique_ptr<Grouping>& g) {
    return "(group " + std::visit(*this, g->expression) + ")";
}

std::string AstPrinter::operator()(const std::unique_ptr<Assignment>& a) {
    return "(assign " + getLexeme(a->name) + " " + std::visit(*this, a->value) + ")";
}

std::string AstPrinter::operator()(const Variable& v) {
    return std::string(getLexeme(v.name));
}

std::string AstPrinter::operator()(const Literal& l) {
    return std::visit([this](auto&& arg) -> std::string {
        using T = std::decay_t<decltype(arg)>;
        
        if constexpr (std::is_same_v<T, std::string>) {
            return "\"" + arg + "\"";
        }
        else if constexpr (std::is_same_v<T, bool>) {
            return arg ? "true" : "false";
        }
        else if constexpr (std::is_same_v<T, char>) {
            return std::string(1, arg);
        }
        else {
            return std::to_string(arg);
        }
    }, l.value);
}

std::string AstPrinter::getLexeme(const Token& t) {
    return std::string(source.substr(t.start, t.length));
}