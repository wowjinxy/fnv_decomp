#pragma once
#include <cstddef>

// Shared view of the 0x80-byte collision input. The +64 spare sector
// belongs to the destination, even when the source has allocated one.
struct alignas(16) FnvProcessInput {
    unsigned first;
    volatile unsigned filter;
    unsigned rest[4];
    unsigned char gap18[8];
    unsigned char vectors[0x30];
    unsigned stepAndQuality[5];
    void* spare;
    unsigned dynamics;
    unsigned char welding, skip, gap6e[2];
    unsigned config;

    FnvProcessInput* copyFields(const FnvProcessInput& source);
    static void releaseSpare(void* p);
};
static_assert(sizeof(FnvProcessInput) == 0x80 && offsetof(FnvProcessInput, vectors) == 0x20);
static_assert(offsetof(FnvProcessInput, spare) == 0x64 && offsetof(FnvProcessInput, config) == 0x70);
