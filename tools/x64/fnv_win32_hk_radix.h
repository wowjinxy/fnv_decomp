#pragma once
#include <cstddef>

// D9FCF0 moves entire words; only the low 16 bits participate in the sort.
// Both arrays are padded by the caller to a multiple of four records.
void __cdecl hkRadixSort_sort16(unsigned int* data, int numObjects, unsigned int* buffer);

struct alignas(unsigned int) SweepSortKey {
    unsigned short key, idx;
};
static_assert(sizeof(SweepSortKey) == sizeof(unsigned int) && offsetof(SweepSortKey, idx) == 2);

__forceinline void sortSweepKeys(SweepSortKey* data, int count, SweepSortKey* scratch) {
    hkRadixSort_sort16(reinterpret_cast<unsigned int*>(data), count,
                       reinterpret_cast<unsigned int*>(scratch));
}
