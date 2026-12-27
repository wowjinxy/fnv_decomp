#pragma once
#include "NiDefaultBound.h"
#include <string.h>

// PC 0043D450 borrows AVObject +20 or the shared NiMain storage.
// Shader passes may keep the address; only copy for value consumers.
namespace FnvScene {
inline NiBound* BoundOrDefault(NiBound* bound)
{
    return bound ? bound : &::DAT_011f4288;
}

// Some matching units have local four-word views rather than NiBound.
// Copy the object representation into those records without aliasing them.
template<class T>
inline void CopySceneBound(T& out, const void* bound)
{
    static_assert(sizeof(T) == 16 && sizeof(NiBound) == 16);
    static_assert(offsetof(NiBound, m_kCenter) == 0 && offsetof(NiBound, m_fRadius) == 12);
    static_assert(__is_trivially_copyable(T));
    memcpy(&out, bound ? bound : &::DAT_011f4288, sizeof(out));
}
}
