#pragma once
#include "callable.hpp"
#include "expr.hpp"
#include "api.hpp"
#include <vector>
#include <variant>
#include <cstdio>

class Interpreter;

inline int getIntSafe(const CValue& val) {
    if (std::holds_alternative<int>(val)) return std::get<int>(val);
    if (std::holds_alternative<float>(val)) return static_cast<int>(std::get<float>(val));
    return 0;
}

inline float getFloatSafe(const CValue& val) {
    if (std::holds_alternative<float>(val)) return std::get<float>(val);
    if (std::holds_alternative<int>(val)) return static_cast<float>(std::get<int>(val));
    return 0.0f;
}

inline std::string getStringSafe(const CValue& val) {
    if (std::holds_alternative<std::string>(val)) return std::get<std::string>(val);
    if (std::holds_alternative<int>(val)) return std::to_string(std::get<int>(val));
    if (std::holds_alternative<float>(val)) return std::to_string(std::get<float>(val));
    return "<unknown_type>";
}

inline char getCharSafe(const CValue& val) {
    if (std::holds_alternative<char>(val)) return std::get<char>(val);
    if (std::holds_alternative<int>(val)) return static_cast<char>(std::get<int>(val));
    return '?';
}

inline DroneCallbacks* getCallbackSafe(int id) {
    auto it = callbacks.find(id);
    if (it == callbacks.end()) return nullptr;
    return &it->second;
}

inline CPointer getPointerSafe(const CValue& val) {
    if (std::holds_alternative<CPointer>(val)) return std::get<CPointer>(val);
    return CPointer{0};
}

class NativeMineFunction : public Callable {
public:
    int arity() override { return 1; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeScanFunction : public Callable {
public:
    int arity() override { return 2; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativePrintfFunction : public Callable {
public:
    int arity() override { return -1; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeMoveFunction : public Callable {
public:
    int arity() override { return 2; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeStopFunction : public Callable {
public:
    int arity() override { return 0; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeIsMovingFunction : public Callable {
public:
    int arity() override { return 0; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeCargoFunction : public Callable {
public:
    int arity() override { return 1; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeGetCargoAmountFunction : public Callable {
public:
    int arity() override { return 1; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeDropCargoFunction : public Callable {
public:
    int arity() override { return 2; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeFireCannonFunction : public Callable {
public:
    int arity() override { return 1; };
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeFireMissileFunction : public Callable {
public:
    int arity() override { return 2; };
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeGetPowerFunction : public Callable {
public:
    int arity() override { return 0; };
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeFollowFunction : public Callable {
public:
    int arity() override { return 1; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};

class NativeIsFollowingFunction : public Callable {
public:
    int arity() override { return 0; }
    CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override;
};