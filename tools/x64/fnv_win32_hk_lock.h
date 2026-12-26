#pragma once

#include <cstddef>

// CF6DA0 constructs one Win32 critical section in caller-owned storage.
// Owners already destroy these explicitly; never add an implicit destructor.
struct FnvHkLock {
    explicit FnvHkLock(unsigned spinCount) noexcept;
    void close() noexcept;
    void enter() noexcept;
    void leave() noexcept;
    static FnvHkLock* allocate(unsigned spinCount);
    void release();

    alignas(4) unsigned char storage[24];
};
static_assert(sizeof(FnvHkLock) == 0x18 && offsetof(FnvHkLock, storage) == 0);

// Non-owning PC check fields, including the untouched bit stack at +6.
struct FnvHkCheck {
    FnvHkCheck() noexcept : threadId(0xfffffff1u), count(0x8000) {}
    unsigned threadId;
    unsigned short count;
    unsigned short marks;
    void disable();
    void reset();
};
static_assert(sizeof(FnvHkCheck) == 8 && offsetof(FnvHkCheck, count) == 4 &&
              offsetof(FnvHkCheck, marks) == 6);
