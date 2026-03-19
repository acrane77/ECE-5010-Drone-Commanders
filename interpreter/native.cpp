#include "native.hpp"
#include "interpreter.hpp"  

// mine(int id) function
CValue NativeMineFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    int targetID = getIntSafe(args[0]);
    return host_mine_ptr(targetID);
}

// scan(float radius, int& count) fn
CValue NativeScanFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    float radius = getFloatSafe(args[0]);
    CPointer countPtr = getPointerSafe(args[1]);
    const char* typeNames[] = { "Unknown", "Asteroid", "Enemy", "Planet", "Drone", "Player" };

    if (!host_scan_count_ptr || !host_scan_fill_ptr) {
        interpreter.writeMemory(countPtr.address, 0);
        return CPointer{0};
    }

    int count = host_scan_count_ptr(radius);
    std::vector<CValue> results;

    if (count > 0) {
        std::vector<FfiScanResults> buffer(count);
        host_scan_fill_ptr(buffer.data());

        for (int i = 0; i < count; i++) {
            auto instance = std::make_shared<CInstance>(nullptr, interpreter.getSource());
            int typeidx = buffer[i].type;
            std::string typeName = (typeidx >= 0 && typeidx < 6) ? typeNames[typeidx] : "Unknown";

            instance->setNative("id", (int)buffer[i].id);
            instance->setNative("type", typeName);
            instance->setNative("distance", buffer[i].distance);
            instance->setNative("x", buffer[i].x); 
            instance->setNative("y", buffer[i].y); 
            results.push_back(instance);
        }
    }

    auto array = std::make_shared<CArray>(std::move(results));

    if (interpreter.scanResultsAddress < 0)
        interpreter.scanResultsAddress = interpreter.allocMemory(array);
    else
        interpreter.writeMemory(interpreter.scanResultsAddress, array);

    interpreter.writeMemory(countPtr.address, count);
    return CPointer{interpreter.scanResultsAddress};
}

// printf(string, args)
CValue NativePrintfFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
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
            while (i < format.length() && validSpecifiers.find(format[i]) == std::string::npos) i++;

            if (i >= format.length()) { 
                result += format.substr(start); 
                break; 
            }

            std::string token = format.substr(start, i - start + 1);
            char specifier = format[i];
            char buffer[256];

            if (argi >= (int)args.size()) throw std::runtime_error("Not enough arguments provided for format string in printf()");

            if (specifier == 'd' || specifier == 'i') {
                snprintf(buffer, sizeof(buffer), token.c_str(), getIntSafe(args[argi]));
            } 
            else if (specifier == 'u' || specifier == 'x' || specifier == 'X') {
                snprintf(buffer, sizeof(buffer), token.c_str(), (unsigned int)getIntSafe(args[argi]));
            } 
            else if (specifier == 'f') {
                snprintf(buffer, sizeof(buffer), token.c_str(), getFloatSafe(args[argi]));
            } 
            else if (specifier == 'c') {
                snprintf(buffer, sizeof(buffer), token.c_str(), getCharSafe(args[argi]));
            } 
            else if (specifier == 's') {
                snprintf(buffer, sizeof(buffer), token.c_str(), getStringSafe(args[argi]).c_str());
            } 
            else if (specifier == 'p') {
                CPointer ptr = getPointerSafe(args[argi]);
                snprintf(buffer, sizeof(buffer), "0x%04X", ptr.address);
            }

            result += buffer;
            argi++;
        }
        else result += format[i];
    }

    if (host_printf_ptr != nullptr) host_printf_ptr(result.c_str());

    if (argi < (int)args.size()) throw std::runtime_error("Too many arguments provided for format string in printf()");

    return static_cast<int>(result.length());
}

CValue NativeMoveFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    float x = getFloatSafe(args[0]);
    float y = getFloatSafe(args[1]);
    if (host_move_ptr) host_move_ptr(x, y);
    return 0;
}

CValue NativeStopFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    if (host_stop_ptr) host_stop_ptr();
    return 0;
}

CValue NativeIsMovingFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    if (host_is_moving_ptr) return host_is_moving_ptr();
    return 0;
}

CValue NativeCargoFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    CPointer countPtr = getPointerSafe(args[0]);

    if (!host_cargo_count_ptr || !host_cargo_fill_ptr) {
        interpreter.writeMemory(countPtr.address, 0);
        return CPointer{0};
    }

    int count = host_cargo_count_ptr();
    std::vector<CValue> results;

    if (count > 0) {
        std::vector<FfiCargoSlot> buffer(count);
        host_cargo_fill_ptr(buffer.data());

        for (int i = 0; i < count; i++) {
            auto instance = std::make_shared<CInstance>(nullptr, interpreter.getSource());
            instance->setNative("amount", (int)buffer[i].amount);
            instance->setNative("name", std::string(buffer[i].name));
            results.push_back(instance);
        }
    }

    auto array = std::make_shared<CArray>(std::move(results));

    if (interpreter.cargoResultsAddress < 0) 
        interpreter.cargoResultsAddress = interpreter.allocMemory(array);
    else   
        interpreter.writeMemory(interpreter.cargoResultsAddress, array);

    interpreter.writeMemory(countPtr.address, count);
    return CPointer{interpreter.cargoResultsAddress};
}

CValue NativeGetCargoAmountFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    int index = getIntSafe(args[0]);
    if (host_get_cargo_amount_ptr) return host_get_cargo_amount_ptr(index);
    return -1;   
}

CValue NativeFireCannonFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    int targetIndex = getIntSafe(args[0]);
    if (host_fire_cannon_ptr) return host_fire_cannon_ptr(targetIndex);
    return 0;
}

CValue NativeFireMissileFunction::call(Interpreter& interpreter, const std::vector<CValue>& args) {
    float x = getFloatSafe(args[0]);
    float y = getFloatSafe(args[1]);
    if (host_fire_missile_ptr) return host_fire_missile_ptr(x, y);
    return 0;
}