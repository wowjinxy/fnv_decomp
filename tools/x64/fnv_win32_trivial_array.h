#pragma once
#include <stddef.h>

void* __cdecl FormHeap_Allocate(unsigned);
void __cdecl FormHeapFreeAndLog_00401030(void*);
void* __cdecl Reallocate(void*, unsigned);

namespace FnvArray {
// 104F3E8, 1070660, 1088450: scalar delete, allocate, free, resize.
// Use explicit slots so the caller's flags and returned address survive.
struct Storage;
struct Slots {
    void* (__thiscall* destroy)(Storage*, unsigned);
    void* (__thiscall* allocate)(Storage*, unsigned);
    void (__thiscall* release)(Storage*, void*);
    void* (__thiscall* resize)(Storage*, void*, unsigned);
};
struct Storage {
    const Slots* methods;
    void* buffer;
    unsigned size;
    unsigned capacity;
    // 8454F0 -> 72BA80 (trivial elements) and 6A8500.
    void Clear(bool freeStorage) {
        if (!buffer) return;
        if (freeStorage) {
            methods->release(this, buffer);
            buffer = nullptr;
            capacity = 0;
        }
        size = 0;
    }
};
static_assert(sizeof(Slots) == 16 && offsetof(Slots, release) == 8);
static_assert(sizeof(Storage) == 16 && offsetof(Storage, buffer) == 4);
static_assert(offsetof(Storage, size) == 8 && offsetof(Storage, capacity) == 12);

enum Kind { Follower, Recipe, Idle };
template<Kind K> struct Array : Storage {
    enum : unsigned { stride = K == Follower ? 16 : 4 };
    static void* __fastcall Allocate(Storage*, void*, unsigned count) {
        return FormHeap_Allocate(count * stride);
    }
    static void __fastcall Release(Storage*, void*, void* p) {
        FormHeapFreeAndLog_00401030(p);
    }
    static void* __fastcall Resize(Storage*, void*, void* p, unsigned count) {
        return Reallocate(p, count * stride);
    }
    static void* __fastcall Destroy(Storage* self, void*, unsigned flags) {
        self->methods = Table();
        self->Clear(true);
        if (flags & 1) FormHeapFreeAndLog_00401030(self);
        return self;
    }
    static const Slots* Table() {
        // Win32 __fastcall consumes ECX (this) and unused EDX; the
        // remaining arguments use the __thiscall stack, callee cleanup.
        static const Slots table = {
            reinterpret_cast<decltype(Slots::destroy)>(&Destroy),
            reinterpret_cast<decltype(Slots::allocate)>(&Allocate),
            reinterpret_cast<decltype(Slots::release)>(&Release),
            reinterpret_cast<decltype(Slots::resize)>(&Resize)
        };
        return &table;
    }
    // The three constructor calls pass equal size and capacity. Their
    // element loops use placement new without initializing the bytes.
    void InitializeArray(unsigned count) {
        methods = Table();
        buffer = nullptr;
        size = capacity = 0;
        if (count) {
            buffer = methods->allocate(this, count);
            capacity = size = count;
        }
    }
    void FinishArray() {
        methods = Table();
        Clear(true);
    }
};
}
