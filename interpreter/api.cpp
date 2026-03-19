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

void (*host_move_ptr)(float, float) = nullptr;
void (*host_stop_ptr)() = nullptr;
int (*host_is_moving_ptr)() = nullptr;

int (*host_cargo_count_ptr)() = nullptr;
void (*host_cargo_fill_ptr)(FfiCargoSlot*) = nullptr;
int (*host_get_cargo_amount_ptr)(int) = nullptr;

int (*host_fire_cannon_ptr)(int) = nullptr;
int (*host_fire_missile_ptr)(float, float) = nullptr;

// Function callbacks
EXPORT void init_callbacks(
    int (*mine_cb)(int),
    int (*scan_count_cb)(float),
    void (*scan_fill_cb)(FfiScanResults*),
    void (*printf_cb)(const char*),
    void (*move_cb)(float, float),
    void (*stop_cb)(),
    int (*is_moving_cb)(),
    int (*cargo_count_cb)(),
    void (*cargo_fill_cb)(FfiCargoSlot*),
    int (*get_cargo_amount_cb)(int),
    int (*fire_cannon_cb)(int),
    int (*fire_missile_cb)(float, float))
{

    host_mine_ptr = mine_cb;

    host_scan_fill_ptr = scan_fill_cb;
    host_scan_count_ptr = scan_count_cb;

    host_printf_ptr = printf_cb;

    host_move_ptr = move_cb;
    host_stop_ptr = stop_cb;
    host_is_moving_ptr = is_moving_cb;

    host_cargo_count_ptr = cargo_count_cb;
    host_cargo_fill_ptr = cargo_fill_cb;
    host_get_cargo_amount_ptr = get_cargo_amount_cb;
    host_fire_cannon_ptr = fire_cannon_cb;
    host_fire_missile_ptr = fire_missile_cb;
}

// Called every tick() to keep drone struct up to date
EXPORT void sync_drone_state(float x, float y, float dx, float dy, int health, float battery, int cargo, int max_cargo) {
    if (!interpreter) return;

    try {
        interpreter->syncDroneState(x, y, dx, dy, health, battery, cargo, max_cargo);
    }
    catch (std::exception& e) {
        lastError = e.what();
        if (host_printf_ptr) {
            std::string err = std::string("\nFatal Load Error: ") + lastError + "\n";
            host_printf_ptr(err.c_str());
        }
    }
    catch(...) {
        lastError = "Unknown fatal error during drone sync.";
        if (host_printf_ptr) host_printf_ptr(lastError.c_str());
    }
}

EXPORT const char* getError() {
    return lastError.c_str();
}

// Abstract main outside of load for syncing drone state properly.
EXPORT void execute_main() {
    if (!interpreter) return;
    try {
        if (interpreter->containsfn("main")) interpreter->callfn("main");
    }
    catch (std::exception& e) {
        lastError = e.what();
        if (host_printf_ptr) host_printf_ptr(lastError.c_str());
    }
}

// Load & run source code
EXPORT bool load(const char* sourceString) {
    try {
        lastError = "";

        // Prepend DroneState self-reference to allow user to read values of current drone
        // Technically this could be wrote to (DroneState drone.health = 10000) but this will be prevented in C#
        std::string droneState = "struct DroneState { float x; float y; float dx; float dy; int health; float battery; int cargo; int max_cargo; }; const DroneState drone = DroneState(0.0, 0.0, 0.0, 0.0, 100, 100.0, 0, 100);\n";
        std::string cargoSlot = "struct CargoSlot { int amount; str name; };";
        std::string scanResult = "struct ScanResult { int id; str type; float distance; float x; float y; };";

        source = cargoSlot + scanResult + droneState + std::string(sourceString);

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

        // Ensure the script has an entry point (or weird behaviour)
        bool hasMain = false;
        bool hasTick = false;

        for (const auto& stmt : ast) {
            if (Function* fn = dynamic_cast<Function*>(stmt.get())) {
                std::string_view name = source.substr(fn->name.start, fn->name.length);
                if (name == "main") hasMain = true;
                if (name == "tick") hasTick = true;
            }
        }

        if (!hasMain && !hasTick) {
            lastError = "Entry point missing: script must define void main() or void tick().";
            if (host_printf_ptr) {
                std::string err = std::string("\nFatal Load Error: ") + lastError + "\n";
                host_printf_ptr(err.c_str());
            }
            return false;
        }

        interpreter = std::make_unique<Interpreter>(source);
        interpreter->interpret(ast);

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
    catch (std::exception& e) {
        lastError = e.what();
        if (host_printf_ptr) {
            std::string err = std::string("\nFatal Runtime Error: ") + lastError + "\n";
            host_printf_ptr(err.c_str());
        }

        return false;
    }
    catch (...) {
    lastError = "\nUnknown Fatal Load Error during script load.";
    if (host_printf_ptr) host_printf_ptr(lastError.c_str());
    
    return false;
    }
}