#pragma once
#include <unordered_map>
#include <stdexcept>
#include "expr.hpp"

// Virtual Memory class (real pointers are too dangerous)
class Memory {
    int address = 0x1000; // Fake stack address starting at 0x1000
    std::unordered_map<int, CValue> memory; // Our RAM is just a map

    public:
    // Allocate memory
    int allocate(CValue value);

    // Read memory
    CValue read(int location);

    // Write to memory
    void write(int location, CValue value);
};
