#pragma once
#include <cstddef>

class hkpConstraintAtom;
class hkpConstraintInstance;
void __cdecl CopyMemoryBackward(void*, void*, unsigned int);
extern "C" void __cdecl hkSmallArrayUtil__reserve(void*, unsigned int, unsigned int);

namespace fnv_00d27ac0 {
struct Entity;
struct alignas(16) ConstraintInternal {
    hkpConstraintInstance* constraint;
    Entity* bodies[2];
    hkpConstraintAtom* atoms;
    unsigned short atomSize;
    unsigned char flags;
    unsigned char priority;
    unsigned short unk14, unk16, unk18;
    unsigned char masterIndex;
    unsigned char callbacks;
    char* runtime;
    unsigned short runtimeSize;
    unsigned short slaveIndex;
    unsigned int unk24, unk28, unk2c;
};

struct InternalArray {
    ConstraintInternal* data;
    unsigned short size, capacity;
    void hkSmallArray_hkConstraintInternal_insertAt(int, ConstraintInternal*);
    void Insert(int, ConstraintInternal*, int);
};

static_assert(sizeof(InternalArray) == 8 && offsetof(InternalArray, capacity) == 6);
static_assert(sizeof(ConstraintInternal) == 0x30 && alignof(ConstraintInternal) == 16);
static_assert(offsetof(ConstraintInternal, flags) == 0x12);
static_assert(offsetof(ConstraintInternal, runtime) == 0x1c);
static_assert(offsetof(ConstraintInternal, slaveIndex) == 0x22);
}
