#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include <string>
#include <memory>
#include <exception>
#include "api.hpp"

void (*host_printf_ptr)(const char*) = nullptr;
int (*host_get_power_ptr)(FfiPowerState*) = nullptr;
std::unordered_map<int, DroneCallbacks> callbacks;

struct DroneInstance {
    std::unique_ptr<Interpreter> interpreter;
    std::string source;
    std::vector<Token> tokens;
    std::vector<std::unique_ptr<Statement>> ast;
    std::string lastError;
};

static std::unordered_map<int, DroneInstance> instances;

static DroneInstance* getInstance(int id) {
    auto it = instances.find(id);
    if (it == instances.end()) return nullptr;
    return &it->second;
}

static void reportError(int id, const std::string& msg) {
    auto it = instances.find(id);
    if (it != instances.end()) it->second.lastError = msg;

    auto cb = callbacks.find(id);
    if (cb != callbacks.end() && cb->second.printf)
        cb->second.printf(msg.c_str());
    else if (host_printf_ptr)
        host_printf_ptr(msg.c_str());
}

// Function callbacks
EXPORT void init_callbacks(
    int id,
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
    int (*fire_missile_cb)(float, float),
    void (*get_power_cb)(FfiPowerState*),
    void (*follow_cb)(int),
    int (*is_following_cb)(),
    int (*drop_cargo_cb)(int, int))
{
    DroneCallbacks cb;
    cb.mine = mine_cb;
    cb.scan_count = scan_count_cb;
    cb.scan_fill = scan_fill_cb;
    cb.printf = printf_cb;
    cb.move = move_cb;
    cb.stop = stop_cb;
    cb.is_moving = is_moving_cb;
    cb.cargo_count = cargo_count_cb;
    cb.cargo_fill = cargo_fill_cb;
    cb.get_cargo_amount = get_cargo_amount_cb;
    cb.fire_cannon = fire_cannon_cb;
    cb.fire_missile = fire_missile_cb;
    cb.get_power = get_power_cb;
    cb.follow = follow_cb;
    cb.is_following = is_following_cb;
    cb.drop_cargo = drop_cargo_cb;

    callbacks[id] = cb;
    if (!host_printf_ptr) host_printf_ptr = printf_cb;
}

// Called every tick() to keep drone struct up to date
EXPORT void sync_drone_state(int id, float x, float y, float dx, float dy, int health, float battery, int cargo, int max_cargo) {
    auto* inst = getInstance(id);
    if (!inst || !inst->interpreter) return;

    try {
        inst->interpreter->syncDroneState(x, y, dx, dy, health, battery, cargo, max_cargo);
    }
    catch (std::exception& e) {
        reportError(id, std::string("\nFatal Sync Error: ") + e.what() + "\n");
    }
}

EXPORT const char* getError(int id) {
    auto it = instances.find(id);
    if (it == instances.end()) return "";
    return it->second.lastError.c_str();
}

// Abstract main outside of load for syncing drone state properly.
EXPORT void execute_main(int id) {
    auto* inst = getInstance(id);
    if (!inst || !inst->interpreter) return;

    try {
        if (inst->interpreter->containsfn("main"))
            inst->interpreter->callfn("main");
    }
    catch (std::exception& e) {
        reportError(id, e.what());
    }
}

// Load the interpreter onto the drone
EXPORT bool load(int id, const char* sourceString) {
    DroneInstance inst;

    try {
        inst.lastError = "";

        std::string droneState = "struct DroneState { float x; float y; float dx; float dy; int health; float battery; int cargo; int max_cargo; }; const DroneState drone = DroneState(0.0, 0.0, 0.0, 0.0, 100, 100.0, 0, 100);\n";
        std::string cargoSlot = "struct CargoSlot { int amount; str name; };";
        std::string scanResult = "struct ScanResult { int id; str type; float distance; float x; float y; };";
        std::string powerState = "struct PowerState { float battery; float draw; };";

        inst.source = cargoSlot + scanResult + droneState + std::string(sourceString);

        Lexer lexer(inst.source);
        inst.tokens = lexer.tokenize();

        Parser parser(inst.source, inst.tokens);
        auto ast_opt = parser.parse();

        if (!ast_opt.has_value()) {
            inst.lastError = "Parse Error: Parsing failed. Check syntax";
            reportError(id, "\n" + inst.lastError + "\n");
            return false;
        }

        inst.ast = std::move(ast_opt.value());

        bool hasMain = false, hasTick = false;
        for (const auto& stmt : inst.ast) {
            if (Function* fn = dynamic_cast<Function*>(stmt.get())) {
                std::string_view name = inst.source.substr(fn->name.start, fn->name.length);
                if (name == "main") hasMain = true;
                if (name == "tick") hasTick = true;
            }
        }

        if (!hasMain && !hasTick) {
            inst.lastError = "Entry point missing: script must define void main() or void tick().";
            reportError(id, "\nLoad Error: " + inst.lastError + "\n");
            return false;
        }

        inst.interpreter = std::make_unique<Interpreter>(inst.source, id);
        inst.interpreter->interpret(inst.ast);

        instances[id] = std::move(inst);
        return true;
    }
    catch (std::exception& e) {
        inst.lastError = e.what();
        reportError(id, std::string("\nFatal Load Error: ") + inst.lastError + "\n");
        instances[id] = std::move(inst);
        return false;
    }
}

// Tick the interpreter every frame
EXPORT bool tick(int id, float delta) {
    auto* inst = getInstance(id);
    if (!inst || !inst->interpreter) {
        reportError(id, "\nFatal Error: No interpreter found for drone.\n");
        return false;
    }

    try {
        if (inst->interpreter->containsfn("tick"))
            inst->interpreter->callfn("tick", delta);
        return true;
    }
    catch (std::exception& e) {
        reportError(id, std::string("\nFatal Runtime Error: ") + e.what() + "\n");
        return false;
    }
    catch (...) {
        reportError(id, "\nUnknown Fatal Runtime Error.\n");
        return false;
    }
}

EXPORT void destroy(int id) {
    instances.erase(id);
}