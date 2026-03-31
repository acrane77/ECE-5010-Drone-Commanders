#pragma once
#include <unordered_map>

#if defined(_MSC_VER)
    #define EXPORT extern "C" __declspec(dllexport)
#else
    #define EXPORT extern "C" __attribute__((visibility("default")))
#endif

struct FfiScanResults {
    int id;
    int type;
    float distance;
    float x;
    float y;
};

struct FfiCargoSlot {
    int amount;
    char name[64];
};

struct FfiPowerState {
    float battery;
    float draw;
};

// All drone callbacks
struct DroneCallbacks {
    int (*mine)(int) = nullptr;
    int (*scan_count)(float) = nullptr;
    void (*scan_fill)(FfiScanResults*) = nullptr;
    void (*printf)(const char*) = nullptr;
    void (*move)(float, float) = nullptr;
    void (*stop)() = nullptr;
    int (*is_moving)()  = nullptr;
    int (*cargo_count)() = nullptr;
    void (*cargo_fill)(FfiCargoSlot*) = nullptr;
    int (*get_cargo_amount)(int) = nullptr;
    int (*fire_cannon)(int) = nullptr;
    int (*fire_missile)(float, float) = nullptr;
    void (*get_power)(FfiPowerState*) = nullptr;
    void (*follow)(int) = nullptr;
    int (*is_following)() = nullptr;
    int (*drop_cargo)(int, int) = nullptr;
};

extern std::unordered_map<int, DroneCallbacks> callbacks;

// Error reporting before a drone is initialized
extern void (*host_printf_ptr)(const char*);
extern int (*host_get_power_ptr)(FfiPowerState*);