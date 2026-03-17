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

int (*host_mine_ptr)(int) = nullptr;
int (*host_scan_ptr)(int, float) = nullptr;
void (*host_printf_ptr)(const char*) = nullptr;

EXPORT void init_callbacks(int (*mine_cb)(int), int (*scan_cb)(int, float), void (*printf_cb)(const char*)) {
    host_mine_ptr = mine_cb;
    host_scan_ptr = scan_cb;
    host_printf_ptr = printf_cb;
}

EXPORT char* allocString(int length) {
    return new char[length + 1];
}

EXPORT void freeString(char* str) {
    delete[] str;
}

EXPORT const char* getError() {
    return lastError.c_str();
}

EXPORT bool load(const char* sourceString) {
    try {
        lastError = "";
        source = std::string(sourceString);

        Lexer lexer(source);
        tokens = lexer.tokenize();

        Parser parser(source, tokens);
        auto ast_opt = parser.parse();

        if (!ast_opt.has_value()) {
            lastError = "Parse Error: Parsing failed. Check syntax";
            return false;
        }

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

EXPORT bool tick(float delta) {
    if (!interpreter) {
        lastError = "\nFatal Load Error: No entry point found. Please include a main() function.";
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