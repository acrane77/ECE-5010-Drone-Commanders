#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include <string>
#include <memory>
#include <exception>
#include "api.hpp"

std::string source;
std::vector<Token> tokens;
std::vector<std::unique_ptr<Statement>> ast;
std::unique_ptr<Interpreter> interpreter = nullptr;
std::string lastError = "";

int (*host_mine_ptr)(int) = nullptr;
int (*host_scan_count_ptr)(float) = nullptr;
void (*host_scan_fill_ptr)(FfiScanResults*) = nullptr;
void (*host_printf_ptr)(const char*) = nullptr;

// Function callbacks
EXPORT void init_callbacks(
        int (*mine_cb)(int), 
        int (*scan_count_cb)(float), 
        void (*scan_fill_cb)(FfiScanResults*),
        void (*printf_cb)(const char*)) {

    host_mine_ptr = mine_cb;
    host_scan_fill_ptr = scan_fill_cb;
    host_scan_count_ptr = scan_count_cb;
    host_printf_ptr = printf_cb;
}

EXPORT const char* getError() {
    return lastError.c_str();
}

// Load & run source code
EXPORT bool load(const char* sourceString) {
    try {
        lastError = "";

        // Prepend DroneState self-reference to allow user to read values of current drone
        // Technically this could be wrote to (DroneState drone.health = 10000) but this will be prevented in C#
        std::string droneState = "struct DroneState { float x; float y; float dx; float dy; int health; float battery; int cargo; int max_cargo; }; const DroneState drone = DroneState(0.0, 0.0, 0.0, 0.0, 100, 100.0, 0, 100);\n";
        std::string scanResult = "struct ScanResult { int id; int type; float distance; };";

        source = scanResult + droneState + std::string(sourceString);

        // Lex the source string and return the tokens
        Lexer lexer(source);
        tokens = lexer.tokenize();

        // Parse those tokens into the AST
        Parser parser(source, tokens);
        auto ast_opt = parser.parse();

        if (!ast_opt.has_value()) {
            lastError = "Parse Error: Parsing failed. Check syntax";
            return false;
        }

        // Finally run the interpreter over the AST 
        ast = std::move(ast_opt.value());

        interpreter = std::make_unique<Interpreter>(source);
        interpreter->interpret(ast);

        if (interpreter->containsfn("main")) interpreter->callfn("main");

        return true;
    }   
    catch (std::exception& e) {
        lastError = e.what();
        
        if (host_printf_ptr) {
            std::string err = std::string("\nFatal Load Error: ") + lastError + "\n";
            host_printf_ptr(err.c_str());
        }
        return false;
    }
}

// Called every frame in Godot to replace infinite loops, which crash the game when using PInvoke
EXPORT bool tick(float delta) {
    if (!interpreter) {
        lastError = "\nFatal Load Error: No entry point found.";
        return false;
    }

    try {
        if (interpreter->containsfn("tick")) interpreter->callfn("tick", delta);
        
        return true;
    }
    catch (std::exception e) {
        lastError = e.what();
        return false;
    }
    catch (...) {
    lastError = "\nUnknown Fatal Load Error during script load.";
    return false;
    }
}