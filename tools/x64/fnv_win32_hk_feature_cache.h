#pragma once
#include <cstddef>

// D2EB50 operates on the feature data inside the 16-byte aligned TOI cache.
struct FnvHkFeatureCache {
    unsigned short vertices[4];
    unsigned char countA, countB, packedDimensions, trailing;
    void __thiscall flip();
};
static_assert(offsetof(FnvHkFeatureCache, countA) == 8);
static_assert(offsetof(FnvHkFeatureCache, countB) == 9);
static_assert(offsetof(FnvHkFeatureCache, packedDimensions) == 10);
static_assert(sizeof(FnvHkFeatureCache) == 12);
