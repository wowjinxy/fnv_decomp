#pragma once
#include <cstring>

struct alignas(16) FNV_Vec4
{
    float x, y, z, w;
};

static_assert(sizeof(FNV_Vec4) == 16);

// E29CD0 and E2A010 each supply six aligned float quads by address.
// Their compiler-intrinsic types are private to the two original units.
template<class Quad>
inline FNV_Vec4 RayComponents(const Quad& src)
{
    static_assert(sizeof(Quad) == 16 && alignof(Quad) == 16);
    FNV_Vec4 result;
    std::memcpy(&result, &src, sizeof(result));
    return result;
}

extern "C" bool __cdecl Object_ProcessAndReturnValue_00e29920(
    const FNV_Vec4&, const FNV_Vec4&, const FNV_Vec4&,
    const FNV_Vec4&, const FNV_Vec4&, const FNV_Vec4&, float, float);
