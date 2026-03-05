#pragma once
#include <iostream>
#include <string>
#include <fstream>

// Colors for output 
const std::string GREEN = "\033[1;32m";
const std::string RED = "\033[1;31m";
const std::string RESET = "\033[0m";

// static global counters
static int totalTests = 0;
static int passedTests = 0;

// Assert actual == expected
void assertEqual(const std::string& actual, const std::string& expected, const std::string& testName) {
    totalTests++;
    if (actual == expected) {
        std::cout << GREEN << "[PASS] " << RESET << testName << "\n";
        passedTests++;
    } 
    else {
        std::cout << RED << "[FAIL] " << RESET << testName << "\n";
        std::cout << "  Expected: " << expected << "\n";
        std::cout << "  Actual:   " << actual << "\n";
    }
}

// Assert actual == expected
template <typename T>
void assertEqual(const T& actual, const T& expected, const std::string& testName) {
    totalTests++;
    if (actual == expected) {
        std::cout << GREEN << "[PASS] " << RESET << testName << "\n";
        passedTests++;
    } 
    else {
        std::cout << RED << "[FAIL] " << RESET << testName << "\n";
        std::cout << "  Expected: " << expected << "\n";
        std::cout << "  Actual:   " << actual << "\n";
    }
}

// Print summary of tests
void printSummary() {
    if (passedTests == totalTests && totalTests > 0) {
        std::cout << GREEN << "ALL TESTS PASSED (" << passedTests << "/" << totalTests << ")" << RESET << "\n";
    } 
    else {
        std::cout << RED << "SOME TESTS FAILED (" << (totalTests - passedTests) << " failures)" << RESET << "\n";
    }

    std::ofstream logFile("test_results.log", std::ios::app);
    if (logFile.is_open()) {
        logFile << "__TEST_SUMMARY__ " << passedTests << " " << totalTests << "\n";
        logFile.close();
    }
}