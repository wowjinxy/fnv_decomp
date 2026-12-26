#pragma once
#include "hkpBufferSize.h"

class hkpCdBody;
class hkpShapeContainer;
class hkpShapeCollection;
class hkVector4;
class hkTransform;
class hkAabb;
struct GskAgentInput;
struct __declspec(align(16)) hkpShapeBuffer { char m_data[HK_SHAPE_BUFFER_SIZE]; };
static_assert(sizeof(hkpShapeBuffer) == 512 && alignof(hkpShapeBuffer) == 16);

namespace hkBvTreeAgent3 {
const hkpShapeContainer* __cdecl GetContainerFromBody(const hkpCdBody*, hkpShapeBuffer&);
const hkpShapeCollection* __cdecl GetCollectionFromBody(const hkpCdBody*, hkpShapeBuffer&);
}

int __cdecl hkBvTreeAgent3_calcAabbAndQueryTree(const hkpCdBody&, const hkpCdBody&, const hkTransform&,
    const hkVector4&, const GskAgentInput&, hkAabb*, unsigned*, int);

struct LessU32 {
    int pad;
    bool operator()(unsigned a, unsigned b) const { return a < b; }
};
extern "C" void __cdecl QuickSortRange(unsigned*, int, int, LessU32);

inline int finishTreeHits(unsigned* keys, int count) {
    if (count > 1)
        QuickSortRange(keys, 0, count - 1, LessU32{});
    keys[count] = 0xffffffffu;
    return count;
}
