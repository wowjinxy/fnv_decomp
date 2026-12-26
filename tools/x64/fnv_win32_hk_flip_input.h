#pragma once
#include "hkTransform.h"

// DA4920 leaves +08, +14..1f and +60..6f in the destination untouched.
struct S00da4920_Blob {
    unsigned int bodyA, bodyB, additionalBody, context, manager;
    unsigned int reserved[3];
    hkTransform transform;
    unsigned int timing[4];
    __m128 velocity;
};
static_assert(sizeof(S00da4920_Blob) == 0x80);
static_assert(offsetof(S00da4920_Blob, transform) == 0x20);
static_assert(offsetof(S00da4920_Blob, velocity) == 0x70);
void S00da4920_entry(S00da4920_Blob* src, S00da4920_Blob* dst);
