#pragma once
#include <cstddef>

struct NiStream;

// PC rotation tracks, excluding Euler (slot 16 owns three scalar tracks).
namespace FnvRotationIO {
struct Linear {
    float time, rotation[4];
};
struct Bezier {
    Linear base;
    float intermediate[4];
};
struct TCB {
    Linear base;
    float tension, continuity, bias;
    float controls[2][4];
};
static_assert(sizeof(Linear) == 20 && offsetof(Linear, rotation) == 4);
static_assert(sizeof(Bezier) == 36 && offsetof(Bezier, intermediate) == 20);
static_assert(sizeof(TCB) == 64 && offsetof(TCB, tension) == 20 && offsetof(TCB, controls) == 32);

template<class Key> void* __cdecl Allocate(unsigned count);
template<class Key> void __cdecl Copy(void* destination, const void* source);
template<class Key> void* __cdecl Create(NiStream&, unsigned count);
template<class Key> void __cdecl Save(NiStream&, const void*, unsigned count);
}
