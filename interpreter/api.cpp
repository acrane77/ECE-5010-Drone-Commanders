#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include <string>
#include <memory>
#include <exception>

#define WASM extern "C" __attribute__((visibility("default"))) __attribute__((used))

std::string source;
std::vector<Token> tokens;
std::vector<std::unique_ptr<Statement>> ast;
std::unique_ptr<Interpreter> interpreter = nullptr;
std::string lastError = "";

WASM char* allocString(int length) {
    return new char[length + 1];
}

WASM void freeString(char* str) {
    delete[] str;
}

WASM const char* getError() {
    return lastError.c_str();
}

WASM bool load(const char* sourceString) {
    try {
        lastError = "";
        source = std::string(sourceString);

        Lexer lexer(source);
        tokens = lexer.tokenize();

        Parser parser(source, tokens);
        auto ast_opt = parser.parse();

        if (!ast_opt.has_value()) {
            lastError = "Parsing failed. Check syntax";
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
        return false;
    }
    catch (...) {
        lastError = "Unknown fatal error during script load.";
        return false;
    }
}

WASM bool tick(float delta) {
    if (!interpreter) {
        lastError = "No entry point found. Please include a main() function.";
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
    lastError = "Unknown fatal error during script load.";
    return false;
    }
}