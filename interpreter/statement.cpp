#include "statement.hpp"

void Block::accept(StatementVisitor& visitor) {
    visitor.visit(*this);
}

void Expression::accept(StatementVisitor& visitor) {
    visitor.visit(*this);
}

void Declaration::accept(StatementVisitor& visitor) {
    visitor.visit(*this);
}