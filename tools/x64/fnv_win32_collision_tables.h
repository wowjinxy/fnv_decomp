#pragma once

struct NiStream;
class NiBoundingVolume;
class NiPoint3;

// PC 0126FA7C..0126FAAF. Store function addresses, never call through
// the erased signature. The four heap tables have different dispatch ABIs.
namespace FnvCollision
{
    using Callback = void (__cdecl*)();
    using Loader = NiBoundingVolume* __cdecl(NiStream&);
    Loader LoadSphere, LoadBox, LoadCapsule, LoadLozenge, LoadUnion, LoadHalfSpace;
    using BoxConverter = NiBoundingVolume* __cdecl(unsigned short, const NiPoint3*);
    BoxConverter ConvertToBox;

    struct Tables
    {
        Loader* loaders[6];
        Callback* test;
        Callback* find;
        Callback* triangleTest;
        Callback* triangleFind;
        Callback toSphereFast;
        Callback toSphereSafe;
        BoxConverter* toBox;
    };

    static_assert(sizeof(Tables) == 13 * sizeof(Callback));
    static_assert(sizeof(Callback) == 4);
    extern Tables tables;
    extern bool initialized; // 0126FA5C, not adjacent to the tables
}

extern const char g_0126fab4_arg0[];
