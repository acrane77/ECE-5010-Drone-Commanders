#include "memory.hpp"

int Memory::allocate(CValue value) {
    int addr = address;
    memory[addr] = value;
    address += 0x0004; // Fake addresses increment by 4 bits
    return addr;
}

CValue Memory::read(int location) {
    if (memory.count(location) == 0) throw std::runtime_error("Segmentation Fault: Invalid memory read at " + std::to_string(location));
    return memory[location];
}

void Memory::write(int location, CValue value) {
    if (memory.count(location) == 0) throw std::runtime_error("Segmentation Fault: Invalid memory write at " + std::to_string(location));
    memory[location] = value;
}