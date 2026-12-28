#pragma once
#include "BGSMovableStatic.h"

// The matching unit already owns this complete-object destructor.
struct MovableStaticObject : TESFullName, BGSDestructibleObjectForm, TESObjectSTAT {
    MovableStaticObject();
    virtual ~MovableStaticObject();
    TESSound* soundLoop;
    unsigned char data;
    unsigned char padding[3];
};
struct Unk004fc170 {
    void* DestroyIfFlagged(unsigned int);
};
static_assert(sizeof(MovableStaticObject) == 0x74);
static_assert(offsetof(MovableStaticObject, soundLoop) == 0x6c);
static_assert(offsetof(MovableStaticObject, data) == 0x70);
