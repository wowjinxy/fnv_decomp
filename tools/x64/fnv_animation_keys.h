#pragma once
#include <stddef.h>

// NiAnimationKey: six content rows and six interpolation modes per row.
// These are separate arrays in the PC image. A pointer slot is not a DWORD.
namespace FnvKeys {
enum Operation {
    Fill, Insert, Delete, Allocate, Copy, Save, Equal, Derivative2, Derivative1,
    Interpolate, Curvature, Create, OperationCount
};
enum { Modes = 6, Entries = 6 * Modes };
using Callback = void (__cdecl*)();
struct Registry {
    unsigned char sizes[Entries];
    Callback functions[OperationCount][Entries];
    bool registered[Entries];
};
extern Registry registry;
int RegisterTrack(unsigned slot);

template<class Fn>
struct View {
    Operation op;
    unsigned start;
    Fn operator[](unsigned i) const
    {
        return reinterpret_cast<Fn>(registry.functions[op][start + i]);
    }
};

// time/quaternion, three track counts, interpolation types, byte strides,
// owned channel arrays and cached lookup indices. The file does not contain
// pointers; this stride only applies to the in-memory key array.
struct EulerKey {
    float time, rotation[4];
    unsigned counts[3], types[3];
    unsigned char strides[3];
    void* keys[3];
    unsigned last[3];
#if defined(_M_IX86)
    void ClearFloatKeys();
    void SetChannelValues(void*, unsigned, unsigned, void*, unsigned, unsigned, void*, unsigned, unsigned);
#endif
};
static_assert(sizeof(EulerKey) == (sizeof(void*) == 8 ? 88 : 72), "Euler key layout");
static_assert(offsetof(EulerKey, keys) == 48, "Euler key track offset");
static_assert(offsetof(EulerKey, last) == 48 + sizeof(void*) * 3, "Euler key index offset");
}
