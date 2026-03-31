#include "interpreter.hpp"
#include "environment.hpp"
#include "callable.hpp"
#include <cstdio>

extern void (*host_printf_ptr)(const char*);

void Interpreter::interpret(std::vector<std::unique_ptr<Statement>>& statements)  {
    try {
        for (const auto& statement : statements) {
            execute(*statement);
        }
    } 
    // Catch errors and print them to stdout
    catch (const RuntimeError& e) {
        char buffer[512];
        snprintf(buffer, sizeof(buffer), "\nRuntime Error (%d, %d): %s\n", e.token.pos.line, e.token.pos.col, e.what());

        if (host_printf_ptr != nullptr) host_printf_ptr(buffer);
        else fprintf(stderr, "%s", buffer);
    }

    catch (const std::exception& e) {
        char buffer[512];
        snprintf(buffer, sizeof(buffer), "\nFatal Interpreter Error: %s\n", e.what());

        if (host_printf_ptr != nullptr) host_printf_ptr(buffer);
        else fprintf(stderr, "%s", buffer);
    }

    catch (...) {
        const char* msg = "\nUnknown Fatal Error occurred during script execution.\n";
        if (host_printf_ptr != nullptr) host_printf_ptr(msg);
        else fprintf(stderr, "%s", msg);
    }
}

void Interpreter::execute(Statement& stmt) {
    stmt.accept(*this); // Calls the appropriate visitor method based on the derived statement
}

void Interpreter::executeBlock(std::vector<std::unique_ptr<Statement>>& statements, std::shared_ptr<Environment> env) {
    // Save the current environment to restore it when the block finishes execution
    std::shared_ptr<Environment> previous = this->environment;
    
    try {
        // Switch the interpreter to execute within the new scope
        this->environment = env;
        for (auto& statement : statements) {
            execute(*statement);

            // Halt execution if we aren't in normal mode 
            if (currentState != State::NORMAL) {
                break;
            }
        }
        // Restore original environment
        this->environment = previous;
    } 
    catch (...) {
        // If an exception breaks the flow, restore original environment.
        this->environment = previous;
        throw;
    }

    this->environment = previous;
}

void Interpreter::visit(Expression& stmt) {
    // Evaluate expression (ex "1 + 1;")
    evaluate(stmt.expr);
}

void Interpreter::visit(Declaration& stmt) {
    CValue value;

    // Handle array declarations
    if (stmt.isArray) {
        int size = -1;

        // Array declared has an explicit size
        if (stmt.arraySize) {
            CValue sizeValue = evaluate(*stmt.arraySize);

            // Array size must be integers
            if (!std::holds_alternative<int>(sizeValue)) {
                throw RuntimeError(stmt.variableToken, "Array size must be an integer.");
            }
            size = std::get<int>(sizeValue);

            // Arrays can't have negative sizes
            if (size <= 0) {
                throw RuntimeError(stmt.variableToken, "Array size must be positive.");
            }
        }

        std::vector<CValue> elements;
        
        // Array was initialized with values
        if (stmt.init) {
            CValue initValue = evaluate(*stmt.init);
            if (!std::holds_alternative<std::shared_ptr<CArray>>(initValue)) {
                throw RuntimeError(stmt.variableToken, "Array must be initialized with an array literal { }.");
            }
            // Get initialized elements from ArrayLiteral
            elements = std::get<std::shared_ptr<CArray>>(initValue)->elements;
        }

        // Verify initialized values don't go over the declared size
        if (size != -1) {
            if (elements.size() > size) {
                throw RuntimeError(stmt.variableToken, "Too many elements for array size.");
            }

            // Pad array with default values based on type
            while (elements.size() < size) {
                if (stmt.typeToken.type == TokenType::FLOAT) elements.push_back(0.0f);
                else if (stmt.typeToken.type == TokenType::BOOL) elements.push_back(false);
                else elements.push_back(0); 
            }
        } else {
            if (!stmt.init) {
                throw RuntimeError(stmt.variableToken, "Array size is missing or uninitialized.");
            }
        }

        // Store the array in the environment
        value = std::make_shared<CArray>(std::move(elements));
    }
    // Handle standard variable declarations
    else {
        // Evaluate the statement if it has an initializer
        if (stmt.init) {
            value = evaluate(*stmt.init);
        }
        // Default the statement to 0.
        else {
            if (stmt.typeToken.type == TokenType::FLOAT) value = 0.0f;
            else if (stmt.typeToken.type == TokenType::BOOL) value = false;
            else if (stmt.isPointer) value = CPointer{0};
            else value = 0;
        }
    }

    // Define the variable in the current scope
    environment->define(stmt.variableToken, value, stmt.isConst);
}

void Interpreter::visit(Block& stmt) {
    // Create a new scope by wrapping the current environment
    auto blockEnv = std::make_shared<Environment>(environment.get());
    executeBlock(stmt.statements, blockEnv);
}

void Interpreter::visit(If& stmt) {
    CValue condition = evaluate(stmt.condition);
    
    // Branching logic run then branch or else branch
    if (isTruthy(condition)) {
        execute(*stmt.thenBranch);
    }
    else if (stmt.elseBranch != nullptr) {
        execute(*stmt.elseBranch);
    }
}

void Interpreter::visit(While& stmt) {
    // Count num of iterations to prevent complex infinite while loops like while 1 + 1 == 2
    const int MAX_ITER = 10000;
    int iter = 0;
    
    // Continue aslong as the condition is truthy
    while (isTruthy(evaluate(stmt.condition))) {

        if (++iter > MAX_ITER) throw std::runtime_error("Loop exceeded 10,000 iterations. Please use void tick() {} for an infinite loop.");
        execute(*stmt.body);

        // Handle break statements
        if (currentState == State::BREAK) {
            currentState = State::NORMAL;
            break;
        }

        // Handle continue statements.
        if (currentState == State::CONTINUE) {
            currentState = State::NORMAL;
        }

        // Handle return statements
        if (currentState == State::RETURN) {
            break;
        }

        // Execute increment for desugared for loops
        if (stmt.increment != nullptr) {
            execute(*stmt.increment);
        }
    }
}

void Interpreter::visit(Break& stmt) {
    // Signals the nearest loop to stop
    currentState = State::BREAK;
}

void Interpreter::visit(Continue& stmt) {
    // Signals the nearest loop to continue
    currentState = State::CONTINUE;
}

void Interpreter::visit(Return& stmt) {
    // If 'return x;' evaluate x, if 'return' just return 0
    if (stmt.value) {
        returnValue = evaluate(*stmt.value);
    }
    else {
        returnValue = 0;
    }

    // Enter return state
    currentState = State::RETURN;
}

void Interpreter::visit(Function& stmt) {
    // Create an enclosure by capturing the current environment
    std::shared_ptr<Callable> function = std::make_shared<CFunction>(&stmt, this->environment);

    // Define the function in the environment
    environment->define(stmt.name, function);
}

void Interpreter::visit(Struct& stmt) {
    std::string_view identifier = source.substr(stmt.name.start, stmt.name.length);
    std::shared_ptr<Callable> st = std::make_shared<CStruct>(identifier, &stmt, source);

    environment->define(stmt.name, st);
}

void Interpreter::visit(Reference& stmt) {
    CValue value = evaluate(stmt.pointer); // Evaluate the pointer

    if (!std::holds_alternative<CPointer>(value)) { // Ensure it holds a CPointer
        throw std::runtime_error("Invalid assignment target: cannot dereference a non-pointer.");
    }

    CValue assignmentVal = evaluate(stmt.value);

    int address = std::get<CPointer>(value).address;
    memory.write(address, assignmentVal); // Write to memory
}

CValue Interpreter::operator()(const Literal& expr) {
    // Just return the value of the expression
    return expr.value;
}

CValue Interpreter::operator()(const std::unique_ptr<Grouping>& expr) {
    // Handle parentheses by recursively evaluating the inner expression
    return evaluate(expr->expression);
}

CValue Interpreter::operator()(const std::unique_ptr<UnaryPrefix>& expr) {
    // Evaluate the expression to the right of the operator
    CValue right = evaluate(expr->right);

    switch (expr->op.type) {
        case TokenType::NOT: return !isTruthy(right); // Logical negation (!val)
        case TokenType::MINUS: { // Arithmetic negation (-val)
            if (std::holds_alternative<int>(right)) return -std::get<int>(right);
            if (std::holds_alternative<float>(right)) return -std::get<float>(right);
            throw RuntimeError(expr->op, "Invalid type");
        }
        case TokenType::SIZEOF: { // sizeof() helper for C-arrays
            if (std::holds_alternative<std::shared_ptr<CArray>>(right)) { // Arrays returns element count
                auto arrPtr = std::get<std::shared_ptr<CArray>>(right);
                return static_cast<int>(arrPtr->elements.size());
            }

            else if (std::holds_alternative<std::string>(right)) { // Strings return length
                return static_cast<int>(std::get<std::string>(right).length());
            }
            
            return 1; // Anything else is 1 (char, float, int, etc)
        }
        case TokenType::AMPERSAND: { // Reference
            if (std::holds_alternative<Variable>(expr->right)) { // Check for Variable 
                Token name = std::get<Variable>(expr->right).name;
                return CPointer{environment->getAddress(name)}; // Return a CPointer pointing to the Variable
            }
            throw RuntimeError(expr->op, "Can only take the address of a variable.");
        }
        case TokenType::STAR: { // Dereference
            if (std::holds_alternative<CPointer>(right)) {
                int address = std::get<CPointer>(right).address;
                return memory.read(address); // Read the memory at the address
            }
            throw RuntimeError(expr->op, "Cannot dereference a non-pointer.");
        }
        default: break;
    }
    throw RuntimeError(expr->op, "Unknown unary operation");
}

CValue Interpreter::operator()(const std::unique_ptr<Binary>& expr) {
    // Binary operators require evaluating both sides first
    CValue left = evaluate(expr->left);
    CValue right = evaluate(expr->right);
    TokenType op = expr->op.type;

    // Equality operators
    if (op == TokenType::EQUAL_EQUAL) return left == right;
    if (op == TokenType::NOT_EQUAL) return left != right;

    // Modulo operator
    if (op == TokenType::PERCENT) {
        if (std::holds_alternative<int>(left) && std::holds_alternative<int>(right)) {
            int rightVal = std::get<int>(right);
            if (rightVal == 0) throw RuntimeError(expr->op, "Modulation by zero.");
            return std::get<int>(left) % rightVal;
        }
        throw RuntimeError(expr->op, "Operands for modulo must be integers.");
    }

    // Type checking, must be float or int
    if (!(std::holds_alternative<int>(left) || std::holds_alternative<float>(left)) || !(std::holds_alternative<int>(right) || std::holds_alternative<float>(right))) {
        throw RuntimeError(expr->op, "Operands must be numbers");
    }

    // Turns an int into a float 
    auto toFloat = [](const CValue &v) -> float {
        if (std::holds_alternative<int>(v)) return (float)std::get<int>(v);
        return std::get<float>(v);
    };

    // Integer math, stay as integers
    if (std::holds_alternative<int>(left) && std::holds_alternative<int>(right)) {
        int l = std::get<int>(left);
        int r = std::get<int>(right);

        switch (op) {
            case TokenType::PLUS: return l + r;
            case TokenType::MINUS: return l - r;
            case TokenType::STAR: return l * r;
            case TokenType::SLASH:
                if (r == 0) throw RuntimeError(expr->op, "Division by zero");
                return l / r; // Integer division (5/2 = 2)
            
            case TokenType::GREATER_THAN: return l > r;
            case TokenType::GREATER_EQUAL: return l >= r;
            case TokenType::LESS_THAN: return l < r;
            case TokenType::LESS_EQUAL: return l <= r;
            default: break;
        }
    }
    
    // Convert both potential ints to floats
    float l = toFloat(left);
    float r = toFloat(right);

    // Floating point math
    switch (op) {
        case TokenType::PLUS: return l + r;
        case TokenType::MINUS: return l - r;
        case TokenType::STAR: return l * r;
        case TokenType::SLASH: {
            if (r == 0) throw RuntimeError(expr->op, "Division by zero.");
            return l / r; // Float division (5/2 = 2.5)
        }
        case TokenType::GREATER_THAN: return l > r;
        case TokenType::GREATER_EQUAL: return l >= r;
        case TokenType::LESS_THAN: return l < r;
        case TokenType::LESS_EQUAL: return l <= r;
        default: break;
    }

    throw RuntimeError(expr->op, "Unknown Token");
}

CValue Interpreter::operator()(const std::unique_ptr<Ternary>& expr) {
    // Evaluate the condition before the ?
    CValue condition = evaluate(expr->condition);

    // Determine if the condition is truthy and run that branch
    if (isTruthy(condition)) {
        return evaluate(expr->thenExpr);
    }
    else {
        return evaluate(expr->elseExpr);
    }
}

CValue Interpreter::operator()(const std::unique_ptr<Logical>& expr) {
    CValue left = evaluate(expr->left);

    if (expr->op.type == TokenType::OR) {
        // TokenType::OR => left is true, statement is true
        if (isTruthy(left)) return left;
    }
    else {
        // TokenType::AND => left is false, statment is false
        if (!isTruthy(left)) return left;
    }

    // If left is false (or) or left is true (and) we must check right.
    return evaluate(expr->right);
}

CValue Interpreter::evaluate(const Expr& expr) {
    // Entry point for expression evaluation using the visitor pattern
    return std::visit(*this, expr);
}

bool Interpreter::isTruthy(const CValue& val) {
    // C-style truthiness false, 0, 0.0, '\0' is false-y.
    if (std::holds_alternative<bool>(val)) return std::get<bool>(val); 
    if (std::holds_alternative<int>(val)) return std::get<int>(val) != 0; 
    if (std::holds_alternative<float>(val)) return std::get<float>(val) != 0.0f; 
    if (std::holds_alternative<char>(val)) return std::get<char>(val) != '\0';
    
    return true;
}
   
CValue Interpreter::operator()(const std::unique_ptr<Assignment>& expr) { 
    CValue value = evaluate(expr->value);
    
    try {
        // Save it to the environment using expr->name
        environment->assign(expr->name, value);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(expr->name, e.what());
    }
    
    return value;
}

CValue Interpreter::operator()(const std::unique_ptr<UnaryPostfix>& expr) { 
    // Ensure the left side is actually a variable
    // We use std::get_if to safely check the variant type
    const Variable* var = std::get_if<Variable>(&expr->left);
    if (!var) {
        throw RuntimeError(expr->op, "Invalid assignment target. Postfix operator requires a variable.");
    }

    // Fetch the current value from the environment
    CValue oldValue;
    try {
        oldValue = environment->get(var->name);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(var->name, e.what());
    }

    // Calculate the new value
    CValue newValue;
    if (std::holds_alternative<int>(oldValue)) {
        int v = std::get<int>(oldValue);
        newValue = (expr->op.type == TokenType::INCREMENT) ? (v + 1) : (v - 1);
    } 
    else if (std::holds_alternative<float>(oldValue)) {
        float v = std::get<float>(oldValue);
        newValue = (expr->op.type == TokenType::INCREMENT) ? (v + 1.0f) : (v - 1.0f);
    } 
    else {
        throw RuntimeError(expr->op, "Postfix operator ++/-- requires a numeric variable.");
    }

    // Save the new value back to the environment
    try {
        environment->assign(var->name, newValue);
    } catch (const std::runtime_error& e) {
        throw RuntimeError(var->name, e.what());
    }

    // Return the old value
    return oldValue;
}

CValue Interpreter::operator()(const std::unique_ptr<ArrayLiteral>& expr) {
    // Evaluate a list of expressions to create a new array
    std::vector<CValue> elements;
    for (const auto& element : expr->elements) {
        elements.push_back(evaluate(element));
    }

    // Wrap the raw vector in a shared pointer so the CArray can be passed by ref.
    return std::make_shared<CArray>(std::move(elements));
}

CValue Interpreter::operator()(const std::unique_ptr<ArrayGet>& expr) {
    // Evaluate the identifier/expression and index 
    CValue left = evaluate(expr->left);
    CValue index = evaluate(expr->index);

    if (std::holds_alternative<CPointer>(left)) {
        int addr = std::get<CPointer>(left).address;
        left = memory.read(addr);
    }

    // Make sure its an array
    if (!std::holds_alternative<std::shared_ptr<CArray>>(left)) {
        throw RuntimeError(expr->bracket, "Only arrays can be subscripted.");
    }

    // Make sure the index is an int
    if (!std::holds_alternative<int>(index)) {
        throw RuntimeError(expr->bracket, "Array index must be an integer.");
    }

    auto arrayPtr = std::get<std::shared_ptr<CArray>>(left);
    int i = std::get<int>(index);

    // Prevent interpreter from crashing due to out-of-bounds access
    if (i < 0 || i >= arrayPtr->elements.size()) {
        throw RuntimeError(expr->bracket, "Array index out of bounds.");
    }

    return arrayPtr->elements[i];
}

CValue Interpreter::operator()(const std::unique_ptr<ArraySet>& expr) {
    // Similar to ArrayGet but we assign a new value
    CValue left = evaluate(expr->left);
    CValue index = evaluate(expr->index);

    if (std::holds_alternative<CPointer>(left)) {
        int addr = std::get<CPointer>(left).address;
        left = memory.read(addr);
    }

    if (!std::holds_alternative<std::shared_ptr<CArray>>(left)) {
        throw RuntimeError(expr->bracket, "Only arrays can be subscripted.");
    }

    if (!std::holds_alternative<int>(index)) {
        throw RuntimeError(expr->bracket, "Array index must be an integer.");
    }

    // Pointer to array and index i
    auto arrayPtr = std::get<std::shared_ptr<CArray>>(left);
    int i = std::get<int>(index);

    if (i < 0 || i >= arrayPtr->elements.size()) {
        throw RuntimeError(expr->bracket, "Array index out of bounds.");
    }

    // Evaluate and mutate the vector with the new value
    CValue value = evaluate(expr->value);
    arrayPtr->elements[i] = value;

    // Return it for assignments
    return value;
}

CValue Interpreter::operator()(const std::unique_ptr<Call>& expr) {
    // Evaluate the expression which returns a Callable
    CValue callee = evaluate(expr->callee);

    // Evaluate each argument from left to right
    std::vector<CValue> arguments;
    for (const auto& arg:expr->arguments) {
        arguments.push_back(evaluate(arg));
    }

    // Ensure its a function
    if (!std::holds_alternative<std::shared_ptr<Callable>>(callee)) {
        throw RuntimeError(expr->paren, "Only functions are callable.");
    }

    auto function = std::get<std::shared_ptr<Callable>>(callee);

    // Ensure the number of args matches the definition
    if (function->arity() != -1 && arguments.size() != function->arity()) {
        throw RuntimeError(expr->paren, "Expected " + std::to_string(function->arity()) + " arguments but got " + std::to_string(arguments.size()) + ".");
    }

    // Delegate to CFunction
    return function->call(*this, arguments);
}   

CValue Interpreter::operator()(const std::unique_ptr<StructGet>& expr) {
    CValue object = evaluate(expr->object); 

    if (std::holds_alternative<std::shared_ptr<CInstance>>(object)) {
        auto instance = std::get<std::shared_ptr<CInstance>>(object);

        return instance->get(expr->name);
    }

    throw RuntimeError(expr->name, "Only struct instances have properties.");
}

CValue Interpreter::operator()(const std::unique_ptr<StructSet>& expr) {
    if (std::holds_alternative<Variable>(expr->object)) {
        Token name = std::get<Variable>(expr->object).name;
        std::string_view lexeme = source.substr(name.start, name.length);
        if (environment->isConst(lexeme)) throw RuntimeError(expr->name, "Assignment to const variable '" + std::string(lexeme) + "'.");
    }
    
    CValue object = evaluate(expr->object);

    if (!std::holds_alternative<std::shared_ptr<CInstance>>(object)) {
        throw RuntimeError(expr->name, "Only struct instances have fields.");
    }

    auto instance = std::get<std::shared_ptr<CInstance>>(object);
    CValue value = evaluate(expr->value);
    instance->set(expr->name, value);
    
    return value;
}

CValue Interpreter::operator()(const std::unique_ptr<Reference>& expr) {
    CValue value = evaluate(expr->pointer);

    if (!std::holds_alternative<CPointer>(value)) {
        throw std::runtime_error("Invalid assignment target: cannot dereference a non-pointer.");
    }

    CValue assignmentVal = evaluate(expr->value);
    int address = std::get<CPointer>(value).address;
    memory.write(address, assignmentVal); // write to address

    return assignmentVal; // Returns assigned value
}

CValue Interpreter::operator()(const std::unique_ptr<Cast>& expr) {
    CValue value = evaluate(expr->value);
    TokenType target = expr->type.type;

    // Pointer casts (int*)
    if (expr->ptr) {
        if (std::holds_alternative<int>(value)) {
            return CPointer{std::get<int>(value)};
        }

        if (std::holds_alternative<CPointer>(value)) {
            return value;
        }
        throw RuntimeError(expr->type, "Cannot cast this value to a pointer.");
    }

    // Lambda helper for float conversion
    auto toFloat = [&](const CValue& v) {
        if (std::holds_alternative<float>(v)) return std::get<float>(v);
        if (std::holds_alternative<int>(v)) return static_cast<float>(std::get<int>(v));
        if (std::holds_alternative<char>(v)) return static_cast<float>(std::get<char>(v));
        if (std::holds_alternative<bool>(v)) return static_cast<float>(std::get<bool>(v));
        if (std::holds_alternative<CPointer>(v)) return static_cast<float>(std::get<CPointer>(v).address);
        throw RuntimeError(expr->type, "Cannot cast this value to a number.");
    };

    // Primitive casts
    switch (target) {
        case TokenType::FLOAT : return toFloat(value);
        case TokenType::INT : return static_cast<int>(toFloat(value));
        case TokenType::CHAR : return static_cast<char>(static_cast<int>(toFloat(value)));
        case TokenType::BOOL : return isTruthy(value);
        default : throw RuntimeError(expr->type, "Unsupported type cast.");
    }
}

CValue Interpreter::operator()(const Variable& expr) { 
    // Try to find the variable in the current scope
    try {
        return environment->get(expr.name);
    } 
    catch (const std::runtime_error& e) {
        throw RuntimeError(expr.name, e.what());
    }
}

bool Interpreter::containsfn(const std::string& name) {
    try {
        CValue value = environment->get(name);
        return std::holds_alternative<std::shared_ptr<Callable>>(value);
    }
    catch (...) {
        return false;
    }
}

bool Interpreter::callfn(const std::string& name, float delta) {
    try {
        CValue value = environment->get(name);
        auto callable = std::get<std::shared_ptr<Callable>>(value);
        std::vector<CValue> args;

        if (callable->arity() > 0) {
            args.push_back(delta);
        }

        callable->call(*this, args);
        return true;
    }
    catch (const RuntimeError& e) {
        char buffer[512];
        snprintf(buffer, sizeof(buffer), "\nRuntime Error (%d, %d): %s\n", e.token.pos.line, e.token.pos.col, e.what());
        if (host_printf_ptr != nullptr) host_printf_ptr(buffer);
        else fprintf(stderr, "%s", buffer);
        return false;
    }
    catch (const std::exception& e) {
        char buffer[512];
        snprintf(buffer, sizeof(buffer), "\nFatal Interpreter Error: %s\n", e.what());
        if (host_printf_ptr != nullptr) host_printf_ptr(buffer);
        else fprintf(stderr, "%s", buffer);
        return false;
    }
    catch (...) {
        const char* msg = "\nUnknown Fatal Error occurred during tick() execution.\n";
        if (host_printf_ptr != nullptr) host_printf_ptr(msg);
        else fprintf(stderr, "%s", msg);
        return false;
    }
}

Interpreter::Interpreter(std::string_view source, int id) : memory(), environment(std::make_shared<Environment>(memory, source)), source(source), droneID(id) {}

void Interpreter::syncDroneState(float x, float y, float dx, float dy, int health, float battery, int cargo, int max_cargo) {
    CValue droneVal = environment->get(std::string("drone"));
    auto instance = std::get<std::shared_ptr<CInstance>>(droneVal);

    instance->setNative("x", x);
    instance->setNative("y", y);
    instance->setNative("dx", dx);
    instance->setNative("dy", dy);
    instance->setNative("health", health);
    instance->setNative("battery", battery);
    instance->setNative("cargo", cargo);
    instance->setNative("max_cargo", max_cargo);
}