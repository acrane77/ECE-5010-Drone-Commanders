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

// Function callbacks for C#
extern int (*host_mine_ptr)(int);

extern int (*host_scan_count_ptr)(float);
extern void (*host_scan_fill_ptr)(FfiScanResults*);

extern void (*host_printf_ptr)(const char*);

extern void (*host_move_ptr)(float, float);
extern void (*host_stop_ptr)();
extern int (*host_is_moving_ptr)();

extern int (*host_cargo_count_ptr)();
extern void (*host_cargo_fill_ptr)(FfiCargoSlot*);
extern int (*host_get_cargo_amount_ptr)(int);

extern int (*host_fire_cannon_ptr)(int);
extern int (*host_fire_missile_ptr)(float, float);