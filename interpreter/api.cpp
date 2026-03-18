#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include <string>
#include <memory>
#include <exception>

#if defined(_MSC_VER)
    #define EXPORT extern "C" __declspec(dllexport)
#else
    #define EXPORT extern "C" __attribute__((visibility("default")))
#endif

std::string source;
std::vector<Token> tokens;
std::vector<std::unique_ptr<Statement>> ast;
std::unique_ptr<Interpreter> interpreter = nullptr;
std::string lastError = "";

// Function callbacks for C#
int (*host_mine_ptr)(int) = nullptr;
int (*host_scan_ptr)(int, float) = nullptr;
void (*host_printf_ptr)(const char*) = nullptr;

// Function callbacks
EXPORT void init_callbacks(int (*mine_cb)(int), int (*scan_cb)(int, float), void (*printf_cb)(const char*)) {
    host_mine_ptr = mine_cb;
    host_scan_ptr = scan_cb;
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
        source = "struct DroneState { float x; float y; float dx; float dy; int health; float battery; int cargo; int max_cargo; }; DroneState drone;\n" + std::string(sourceString);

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