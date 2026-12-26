#pragma once
#include <cstddef>

// PC D9A4C0 uses the first pointer in the pool and a fixed 48-byte stride.
// Some callers only describe the bounds or the triangle payload of a node.
struct IdxStand_ {
    char* m_iWordAt00;
    void* ComputeValue_00d9a4c0(int idx);

    template<class View>
    View* nodeAt(int index) {
        static_assert(sizeof(View) <= 48 && 48 % alignof(View) == 0);
        return static_cast<View*>(ComputeValue_00d9a4c0(index));
    }
};
static_assert(sizeof(IdxStand_) == 4 && offsetof(IdxStand_, m_iWordAt00) == 0);

// D9A4D0: compressed bounds, 16-bit child/skip indices, 20-byte nodes.
struct FUN_00d9a4d0_Class {
    int unk00;
    int __thiscall GetEntryOffset(unsigned short value);
};
static_assert(sizeof(FUN_00d9a4d0_Class) == 4);
