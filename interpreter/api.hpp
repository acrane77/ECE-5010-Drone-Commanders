#if defined(_MSC_VER)
    #define EXPORT extern "C" __declspec(dllexport)
#else
    #define EXPORT extern "C" __attribute__((visibility("default")))
#endif

struct FfiScanResults {
    int id;
    int type;
    float distance;
};

// Function callbacks for C#
extern int (*host_mine_ptr)(int);
extern int (*host_scan_count_ptr)(float);
extern void (*host_scan_fill_ptr)(FfiScanResults*);
extern void (*host_printf_ptr)(const char*);