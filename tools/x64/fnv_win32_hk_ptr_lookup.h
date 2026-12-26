#pragma once
#include <cstddef>
class hkMemoryAllocator;

// CB18F0 and CB1980. The last field is a mask, not the live pair count.
struct FUN_00cb18f0_t {
    int m_uiStandInValue;
    int m_iValueAfterStandIn;
    int m_iPairCount;
    int FindSlot(int key);
    int& valueAt(int slot) { return reinterpret_cast<int*>(m_uiStandInValue)[2 * slot + 1]; }
    void rehash(hkMemoryAllocator&, int slots);
    void reservePairs(hkMemoryAllocator&, int count);
    int insert(hkMemoryAllocator&, int key, int value);
    void release(hkMemoryAllocator&);
    void RemoveEntry(int slot);
    void clear();
    int hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(int key);
};
static_assert(sizeof(FUN_00cb18f0_t) == 12 && offsetof(FUN_00cb18f0_t, m_iPairCount) == 8);

// The typed callers keep their own pair types. Only the high ownership
// bit survives a clear; no pointer, mask, or value changes.
template <typename Entry>
inline void fnvHkClearKeys(Entry* pairs, int& flags, int mask) {
    static_assert(sizeof(Entry) == 8);
    FUN_00cb18f0_t map{reinterpret_cast<int>(pairs), flags, mask};
    map.clear();
    flags = map.m_iValueAfterStandIn;
}
int __fastcall LookupBucketValue(FUN_00cb18f0_t* map, int, int key, int* out);
void __cdecl ProcessRecords(unsigned char* start, unsigned char* end, FUN_00cb18f0_t* map);
