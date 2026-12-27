#pragma once
#include <cstddef>
#include <xmmintrin.h>

// 0104E138 is a read-only double, not a comparison with FLT_MAX.
extern const double DAT_0104e138;

namespace FnvHavok {
struct CentroidNode {
    CentroidNode* next;
    unsigned char links[12];
    __m128 point;
};
struct CentroidCache {
    unsigned char prefix[0x24];
    CentroidNode* head;
    int count;
    unsigned char gap2c[0x70 - 0x2c];
    __m128 value;
    __declspec(noinline) const __m128& get();
};
static_assert(offsetof(CentroidNode, point) == 0x10);
static_assert(offsetof(CentroidCache, head) == 0x24 && offsetof(CentroidCache, count) == 0x28);
static_assert(offsetof(CentroidCache, value) == 0x70 && alignof(CentroidCache) == 16);
}
