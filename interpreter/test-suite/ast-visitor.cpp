#include "ast-visitor.hpp"

std::string AstPrinter::visitBinary(const std::unique_ptr<Binary>& b) {
    return "(" + getLexeme(b->op) + " " + std::visit(*this, b->left) + " " + std::visit(*this, b->right) + ")";
}

std::string AstPrinter::visitUnaryPrefix(const std::unique_ptr<UnaryPrefix>& u) {
    return "(" + getLexeme(u->op) + " " + std::visit(*this, u->right) + ")";
}

std::string AstPrinter::visitUnaryPostfix(const std::unique_ptr<UnaryPostfix>& u) {
    return "(postfix " + getLexeme(u->op) + " " + std::visit(*this, u->left) + ")";
}

std::string AstPrinter::visitGrouping(const std::unique_ptr<Grouping>& g) {
    return "(group " + std::visit(*this, g->expression) + ")";
}

std::string AstPrinter::visitAssignment(const std::unique_ptr<Assignment>& a) {
    return "(assign " + getLexeme(a->name) + " " + std::visit(*this, a->value) + ")";
}

std::string AstPrinter::visitLogical(const std::unique_ptr<Logical>& l) {
    return "(" + getLexeme(l->op) + " " + std::visit(*this, l->left) + " " + std::visit(*this, l->right) + ")";
}

std::string AstPrinter::visitTernary(const std::unique_ptr<Ternary>& t) {
    return "(? " + std::visit(*this, t->condition) + " " + std::visit(*this, t->thenExpr) + " " + std::visit(*this, t->elseExpr) + ")";
}

std::string AstPrinter::visitVariable(const Variable& v) {
    return std::string(getLexeme(v.name));
}

std::string AstPrinter::visitLiteral(const Literal& l) {
    return stringify(l.value);
}

std::string AstPrinter::visitArrayLiteral(const std::unique_ptr<ArrayLiteral>& arr) {
    std::string s = "{";
    for (size_t i = 0; i < arr->elements.size(); ++i) {
        s += std::visit(*this, arr->elements[i]);
        if (i < arr->elements.size() - 1) s += ", ";
    }
    s += "}";
    return s;
}

std::string AstPrinter::visitArrayGet(const std::unique_ptr<ArrayGet>& ag) {
    return std::visit(*this, ag->left) + "[" + std::visit(*this, ag->index) + "]";
}

std::string AstPrinter::visitArraySet(const std::unique_ptr<ArraySet>& as) {
    return std::visit(*this, as->left) + "[" + std::visit(*this, as->index) + "] = " + std::visit(*this, as->value);
}

std::string AstPrinter::visitCall(const std::unique_ptr<Call>& c) {
    std::string s = "(call " + std::visit(*this, c->callee);

    for (const auto& arg:c->arguments) {
        s += " " + std::visit(*this, arg);
    }
    
    s += ")";
    return s;
}

std::string AstPrinter::visitStructGet(const std::unique_ptr<StructGet>& sg) {
    return std::visit(*this, sg->object) + "." + getLexeme(sg->name);
}

std::string AstPrinter::visitStructSet(const std::unique_ptr<StructSet>& ss) {
    return std::visit(*this, ss->object) + "." + getLexeme(ss->name) + " = " + std::visit(*this, ss->value);
}

std::string AstPrinter::visitReference(const std::unique_ptr<Reference>& r) {
    return "(deref-assign " + std::visit(*this, r->pointer) + " " + std::visit(*this, r->value) + ")";
}

std::string AstPrinter::visitCast(const std::unique_ptr<Cast>& c) {
    std::string typeStr = std::string(getLexeme(c->type));
    if (c->ptr) {
        typeStr += "*";
    }
    return "(cast " + typeStr + " " + std::visit(*this, c->value) + ")";
}

std::string AstPrinter::getLexeme(const Token& t) {
    return std::string(source.substr(t.start, t.length));
}