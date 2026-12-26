#pragma once
#include <cstddef>
class hkMemoryAllocator;

// CB18F0 and CB1980. The last field is a mask, not the live pair count.
struct FUN_00cb18f0_t {
    int m_uiStandInValue;
    int m_iValueAfterStandIn;
    int m_iPairCount;
    int FindSlot(int key);
    void rehash(hkMemoryAllocator&, int slots);
    int insert(hkMemoryAllocator&, int key, int value);
    void release(hkMemoryAllocator&);
    int RemoveEntry(int);
    int hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(int key);
};
static_assert(sizeof(FUN_00cb18f0_t) == 12 && offsetof(FUN_00cb18f0_t, m_iPairCount) == 8);
int __fastcall LookupBucketValue(FUN_00cb18f0_t* map, int, int key, int* out);
void __cdecl ProcessRecords(unsigned char* start, unsigned char* end, FUN_00cb18f0_t* map);
