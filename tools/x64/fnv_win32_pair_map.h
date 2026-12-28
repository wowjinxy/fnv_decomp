#pragma once

#include <cstddef>

class hkMemoryAllocator;
typedef unsigned __int64 CB1BC0Key;

struct CB1BC0Pair
{
    CB1BC0Key key;
    CB1BC0Key val;
};

// PC 00CB1BC0..00CB204D. The last word is a mask, not the live
// count. The sign bit of the middle word marks external storage.
struct CB1BC0Map
{
    CB1BC0Pair* m_kPrimitiveElement;
    int m_iCapacityFlags;
    int m_iPairCount;

    int InsertKeyValue(hkMemoryAllocator&, CB1BC0Key key, CB1BC0Key val);
    int FindKey(CB1BC0Key key) const;
    CB1BC0Key FindValueForKey(CB1BC0Key key, CB1BC0Key fallback) const;
    void RemoveAt(unsigned index);
    void ProcessEntries_00cb1e00();
    void ClearAndDeallocate(hkMemoryAllocator&);
    void ResizeStorage(hkMemoryAllocator&, int capacity);
    int RemoveKey(CB1BC0Key key);
    void ResizeToFit(hkMemoryAllocator&, int size);
};

static_assert(sizeof(CB1BC0Pair) == 16 && offsetof(CB1BC0Pair, val) == 8);
static_assert(sizeof(CB1BC0Map) == 12);
static_assert(offsetof(CB1BC0Map, m_iCapacityFlags) == 4);
static_assert(offsetof(CB1BC0Map, m_iPairCount) == 8);
