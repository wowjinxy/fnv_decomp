#pragma once
#include "MemoryManagerGlobals.h"
#include <cstddef>

// PC 00A2C890 allocates an array with a count prefix; retain the
// non-trivial destructor and allocator pair even for these scalar keys.
struct ScalarKeyA2
{
    float time, value, tension, continuity, bias, ds, dd;
    ~ScalarKeyA2() throw() {}
    static void* operator new[](size_t n) { return g_memoryManager.Allocate(n); }
    static void operator delete[](void* p) { g_memoryManager.Deallocate(p); }
};
static_assert(sizeof(ScalarKeyA2) == 28);
static_assert(offsetof(ScalarKeyA2, continuity) == 12);
static_assert(offsetof(ScalarKeyA2, bias) == 16);
static_assert(offsetof(ScalarKeyA2, ds) == 20);
static_assert(offsetof(ScalarKeyA2, dd) == 24);

void __cdecl NiTCBFloatKey_CalculateDVals(ScalarKeyA2*, float, float, float, float);
void __cdecl NiTCBFloatKey_FillDerivedVals(ScalarKeyA2*, unsigned int, unsigned int);
