#pragma once
#include "callable.hpp"
#include "expr.hpp"
#include <vector>
#include <variant>
#include <cstdio>

class Interpreter;

extern int (*host_mine_ptr)(int);
extern int (*host_scan_ptr)(int, float);
extern void (*host_printf_ptr)(const char*);

// Safely extract an integer from CValue
inline int getIntSafe(const CValue& val) {
    if (std::holds_alternative<int>(val)) return std::get<int>(val);
    if (std::holds_alternative<float>(val)) return static_cast<int>(std::get<float>(val));
    return 0; 
}

// Safely extract a float from CValue 
inline float getFloatSafe(const CValue& val) {
    if (std::holds_alternative<float>(val)) return std::get<float>(val);
    if (std::holds_alternative<int>(val)) return static_cast<float>(std::get<int>(val));
    return 0.0f; 
}

// Safely extract a string from CValue
inline std::string getStringSafe(const CValue& val) {
    if (std::holds_alternative<std::string>(val)) return std::get<std::string>(val);
    if (std::holds_alternative<int>(val)) return std::to_string(std::get<int>(val));
    if (std::holds_alternative<float>(val)) return std::to_string(std::get<float>(val));
    return "<unknown_type>"; 
}

// Safely extract a char
inline char getCharSafe(const CValue& val) {
    if (std::holds_alternative<char>(val)) return std::get<char>(val);
    if (std::holds_alternative<int>(val)) return static_cast<char>(std::get<int>(val));
    return '?'; 
}

// Safely extract a pointer
inline CPointer getPointerSafe(const CValue& val) {
    if (std::holds_alternative<CPointer>(val)) return std::get<CPointer>(val);
    return CPointer{0}; // Return Address 0 as a nullptr fallback
}

// Defines ship function mine(Asteroid asteroid);
class NativeMineFunction : public Callable {
    public:
        int arity() override { return 1; } 

        CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override {
            int targetID = getIntSafe(args[0]); 
            return host_mine_ptr(targetID); 
        }
};

// Defines ship function scan(Ship ship, float radius);
class NativeScanFunction : public Callable {
    public:
        int arity() override { return 2; } 

        CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override {
            int type = getIntSafe(args[0]); 
            float radius = getFloatSafe(args[1]); 

            return host_scan_ptr(type, radius); 
        }
};

class NativePrintfFunction : public Callable {
    public:
    int arity() override { return -1; } // printf has a variadic arity
    
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override {
        if (args.empty()) throw std::runtime_error("printf() requires at least 1 argument but got none");

        std::string format = getStringSafe(args[0]);
        std::string result = "";

        int argi = 1;

        for (size_t i = 0; i < format.length(); i++) {
            if (format[i] == '%') {
                size_t start = i;

                i++;

                if (i < format.length() && format[i] == '%') {
                    result += '%';
                    continue;
                }
                
                std::string validSpecifiers = "cdifspuxX";
                while (i < format.length() && validSpecifiers.find(format[i]) == std::string::npos) { 
                    i++;
                }

                if (i >= format.length()) {
                    result += format.substr(start);
                    break;
                }

                std::string token = format.substr(start, i - start + 1);
                char specifier = format[i];
                char buffer[256];

                if (argi >= args.size()) throw std::runtime_error("Not enough arguments provided for format string in printf()");
                
                if (specifier == 'd' || specifier == 'i') {
                    snprintf(buffer, sizeof(buffer), token.c_str(), getIntSafe(args[argi]));
                    result += buffer;
                }
                else if (specifier == 'u' || specifier == 'x' || specifier == 'X') {
                    unsigned int uval = static_cast<unsigned int>(getIntSafe(args[argi]));
                    snprintf(buffer, sizeof(buffer), token.c_str(), uval);
                    result += buffer;
                }
                else if (specifier == 'f') {
                    snprintf(buffer, sizeof(buffer), token.c_str(), getFloatSafe(args[argi]));
                    result += buffer;
                }
                else if (specifier == 'c') {
                    snprintf(buffer, sizeof(buffer), token.c_str(), getCharSafe(args[argi]));
                    result += buffer;
                }
                else if (specifier == 's') {
                    snprintf(buffer, sizeof(buffer), token.c_str(), getStringSafe(args[argi]).c_str());
                    result += buffer;
                }
                else if (specifier == 'p') {
                    CPointer ptr = getPointerSafe(args[argi]);
                    snprintf(buffer, sizeof(buffer), "0x%04X", ptr.address);
                    result += buffer;
                }

                argi++;
            }
            else result += format[i];
        }
        if (host_printf_ptr != nullptr) host_printf_ptr(result.c_str());
        if (argi < args.size()) throw std::runtime_error("Too many arguments provided for format string in printf()");

        return static_cast<int>(result.length());
    }
};