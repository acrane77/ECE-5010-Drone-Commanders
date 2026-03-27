#pragma once
#include "visitor.hpp"
#include "statement.hpp"
#include "memory.hpp"
#include <iostream>
#include <variant>
#include <string>
#include <optional>
#include <iostream>

class Environment;

// Represents current execution flow of the interpreter
enum State { NORMAL, BREAK, CONTINUE, RETURN }; 

class Interpreter : public StatementVisitor {
    Memory memory;
    std::shared_ptr<Environment> environment; // Active scope
    std::string_view source; // Source code as a string

    bool isTruthy(const CValue& val); // Determines if a value is truthy

    public:
    // Main entry point: takes an AST and executes the statements
    void interpret(std::vector<std::unique_ptr<Statement>>& statements);

    // Executes a single statement via the visitor pattern
    void execute(Statement& stmt);

    // Executes a block of code in a new environment
    void executeBlock(std::vector<std::unique_ptr<Statement>>& statements, std::shared_ptr<Environment> env);

    // Evaluates an expression and returns its CValue
    CValue evaluate(const Expr& expr);

    // Allocate memory for value
    int allocMemory(CValue value) { return memory.allocate(value); }

    // Write to memory (const safe)
    void writeMemory(int address, CValue value) { memory.write(address, value); }

    // Read from memory
    CValue readMemory(int address) { return memory.read(address); }

    // Sync the drone state with the game
    void syncDroneState(float x, float y, float dx, float dy, int health, float battery, int cargo, int max_cargo);

    // Get source code
    std::string_view getSource() const { return source; }

    // Visitor methods for executing statements
    void visit(Expression& stmt) override;
    void visit(Declaration& stmt) override;
    void visit(Block& stmt) override;
    void visit(If& stmt) override;
    void visit(While& stmt) override;
    void visit(Break& stmt) override;
    void visit(Continue& stmt) override;
    void visit(Return& stmt) override;
    void visit(Function& stmt) override;
    void visit(Struct& stmt) override;
    void visit(Reference& stmt) override;

    // Visitor operators for evaluating expressions
    CValue operator()(const std::unique_ptr<Grouping>& expr);
    CValue operator()(const std::unique_ptr<UnaryPrefix>& expr);
    CValue operator()(const std::unique_ptr<Binary>& expr);
    CValue operator()(const std::unique_ptr<Logical>& expr);
    CValue operator()(const std::unique_ptr<Ternary>& expr);
    CValue operator()(const std::unique_ptr<Assignment>& expr);
    CValue operator()(const std::unique_ptr<UnaryPostfix>& expr);
    CValue operator()(const std::unique_ptr<ArrayLiteral>& expr);
    CValue operator()(const std::unique_ptr<ArrayGet>& expr);
    CValue operator()(const std::unique_ptr<ArraySet>& expr);
    CValue operator()(const std::unique_ptr<Call>& expr);
    CValue operator()(const std::unique_ptr<StructGet>& expr);
    CValue operator()(const std::unique_ptr<StructSet>& expr);
    CValue operator()(const std::unique_ptr<Reference>& expr);
    CValue operator()(const std::unique_ptr<Cast>& expr);
    CValue operator()(const Variable& expr);
    CValue operator()(const Literal& expr);

    explicit Interpreter(std::string_view source, int id);

    State currentState = State::NORMAL; // Current interpreter state
    CValue returnValue = 0; // Return value
    int droneID = -1; // Current drone
    int scanResultsAddress = -1; // For scan() function
    int cargoResultsAddress = -1; // For cargo() function

    bool containsfn(const std::string& name);
    bool callfn(const std::string& name, float delta=0.0f);
};
