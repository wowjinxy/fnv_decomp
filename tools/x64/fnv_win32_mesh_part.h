#pragma once
#include <stddef.h>

class hkReferencedObject;
namespace fnv_00d56e00 {
// ShapesSubpart, walked at stride 0x40 by the mesh destructor. Only the
// child reference array is needed by D56800. The outer loop frees the parts.
struct Elem40
{
    unsigned head[5];
    hkReferencedObject** data;
    int count;
    unsigned capacityFlags;
    unsigned tail[8];
    void ProcessEntries_00d56800();
};
static_assert(sizeof(Elem40) == 0x40);
static_assert(offsetof(Elem40, data) == 0x14);
static_assert(offsetof(Elem40, count) == 0x18);
static_assert(offsetof(Elem40, capacityFlags) == 0x1c);
}
