#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include "visitor.hpp"

// Colors for output 
const std::string GREEN = "\033[1;32m";
const std::string RED = "\033[1;31m";
const std::string RESET = "\033[0m";

// Global counters (static so they are unique to each compilation unit's main)
static int totalTests = 0;
static int passedTests = 0;

inline void assertEqual(const std::string& actual, const std::string& expected, const std::string& testName) {
    totalTests++;
    if (actual == expected) {
        std::cout << GREEN << "[PASS] " << RESET << testName << "\n";
        passedTests++;
    } else {
        std::cout << RED << "[FAIL] " << RESET << testName << "\n";
        std::cout << "  Expected: " << expected << "\n";
        std::cout << "  Actual:   " << actual << "\n";
    }
}

template <typename T>
void assertEqual(const T& actual, const T& expected, const std::string& testName) {
    totalTests++;
    if (actual == expected) {
        std::cout << GREEN << "[PASS] " << RESET << testName << "\n";
        passedTests++;
    } else {
        std::cout << RED << "[FAIL] " << RESET << testName << "\n";
        std::cout << "  Expected: " << expected << "\n";
        std::cout << "  Actual:   " << actual << "\n";
    }
}

inline std::string eval(std::string source) {
    try {
        // 1. Lex
        Lexer lex(source);
        std::vector<Token> tokens = lex.tokenize();

        // 2. Parse (using the public API)
        Parser parser(source, tokens); 
        std::optional<Expr> expr = parser.parse(); 

        // Check if parsing failed (returned nullopt)
        if (!expr.has_value()) {
            return "Parse Error"; 
        }

        // 3. Interpret
        Interpreter interpreter;
        // Dereference the optional (*expr) to get the Expr object
        CValue result = interpreter.evaluate(*expr);
        
        return stringify(result);
    } 
    catch (const RuntimeError& e) {
        return std::string(e.what());
    }
    catch (const std::exception& e) {
        return "Error: " + std::string(e.what());
    }
}

inline void printSummary() {
    // 1. Print the clean human-readable summary to the terminal
    if (passedTests == totalTests && totalTests > 0) {
        std::cout << GREEN << "ALL TESTS PASSED (" << passedTests << "/" << totalTests << ")" << RESET << "\n";
    } else {
        std::cout << RED << "SOME TESTS FAILED (" << (totalTests - passedTests) << " failures)" << RESET << "\n";
    }

    std::ofstream logFile("test_results.log", std::ios::app);
    if (logFile.is_open()) {
        logFile << "__TEST_SUMMARY__ " << passedTests << " " << totalTests << "\n";
        logFile.close();
    }
}