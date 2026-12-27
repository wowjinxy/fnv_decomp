#pragma once
#include <cstddef>
#include "hkArray.h"
#include "hkMemoryRouter.h"

class hkOstream;
void __cdecl hkOstream_printf(hkOstream*, const char*, ...);

// E108B0 / E0EEF0: size includes the trailing zero. The statistics writer
// explicitly frees this buffer at its common exit, not during unwinding.
struct FUN_00e108b0 {
    char* data;
    int size;
    int capacity;

    FUN_00e108b0();
    FUN_00e108b0(const FUN_00e108b0&) = delete;
    FUN_00e108b0& operator=(const FUN_00e108b0&) = delete;

    void reserve(int n) {
        hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().debug();
        const int cap = capacity & 0x3fffffff;
        if (cap < n)
            hkArrayUtil::_reserve(allocator, this, cap * 2 > n ? cap * 2 : n, 1);
        size = n;
    }
    void append(char c) {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        if (size == (capacity & 0x3fffffff))
            hkArrayUtil::_reserveMore(router.debug(), this, 1);
        data[size++] = c;
    }
    void clearAndFree() {
        hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().debug();
        size = 0;
        if ((capacity & 0x80000000u) == 0)
            allocator.bufFree(data, capacity & 0x3fffffff);
    }
};

static_assert(sizeof(FUN_00e108b0)==12 && offsetof(FUN_00e108b0, size)==4 &&
              offsetof(FUN_00e108b0, capacity)==8 && offsetof(hkMemoryRouter, m_debug)==0x14);
