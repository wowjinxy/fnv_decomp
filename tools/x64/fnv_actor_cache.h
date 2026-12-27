#pragma once
#include <cstddef>
#include "CachedValuesOwner.h"

// Win32 views of the shared portion of the process and its optional cache.
// A set bit means the value has been computed, not that it is dirty.
struct FnvCachedValues
{
    float radius;
    float width;
    unsigned char other08[0x1c - 8];
    float paralysis;
    unsigned char other20[0x44 - 0x20];
    unsigned valid;

    bool IsDirty(unsigned mask) const;
    void MarkDirty(unsigned mask);
    void MarkValid(unsigned mask);
};

struct FnvProcessCache
{
    unsigned char prefix[0x2c];
    FnvCachedValues* values;

    bool HasCachedValues() const;
    void MarkDirty(unsigned mask);
    float GetRadius(CachedValuesOwner* owner) const;
    float GetWidth(CachedValuesOwner* owner) const;
    float GetParalysis(CachedValuesOwner* owner) const;
};

static_assert(offsetof(FnvProcessCache, values) == 0x2c);
static_assert(offsetof(FnvCachedValues, width) == 4);
static_assert(offsetof(FnvCachedValues, paralysis) == 0x1c);
static_assert(offsetof(FnvCachedValues, valid) == 0x44);
static_assert(sizeof(FnvCachedValues) == 0x48);
