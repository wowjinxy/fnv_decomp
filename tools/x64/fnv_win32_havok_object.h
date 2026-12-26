#pragma once
#include <cstddef>
#include <cstring>

namespace FnvHavok {
// 00620B80 -> 0044DDC0. A bhk wrapper borrows its native object.
// Do not use this for the identical instruction sequence on arrays.
struct ObjectFields {
    unsigned char prefix[8];
    void* object;
};
static_assert(sizeof(void*) == 4 && offsetof(ObjectFields, object) == 8);

template<class T = void>
inline T* __fastcall borrowed(const void* wrapper)
{
    T* object;
    std::memcpy(&object, static_cast<const unsigned char*>(wrapper) +
                offsetof(ObjectFields, object), sizeof(object));
    return object;
}
}
