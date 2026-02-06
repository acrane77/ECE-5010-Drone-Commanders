#pragma once
#include <iostream>
#include <string>

// Colors for output 
const std::string GREEN = "\033[1;32m";
const std::string RED = "\033[1;31m";
const std::string RESET = "\033[0m";

// Global counters (static so they are unique to each compilation unit's main)
static int totalTests = 0;
static int passedTests = 0;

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

void printSummary() {
    std::cout << "\n------------------------------------------------\n";
    if (passedTests == totalTests && totalTests > 0) {
        std::cout << GREEN << "ALL TESTS PASSED (" << passedTests << "/" << totalTests << ")" << RESET << "\n";
    } else {
        std::cout << RED << "SOME TESTS FAILED (" << (totalTests - passedTests) << " failures)" << RESET << "\n";
    }
}