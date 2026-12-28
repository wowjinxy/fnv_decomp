#pragma once
#include "NiTMapBase.h"
#include "fnv_native_allocator.h"

// 00B601A0. Unlink before dispatching both policies. Do not cache a head
// across callbacks or decrement the live count individually.
template<class Map>
void ClearShaderBuckets(Map& map) {
    static_assert(sizeof(Map) == 16 && offsetof(Map, m_uiHashSize) == 4);
    static_assert(offsetof(Map, m_ppkHashTable) == 8 && offsetof(Map, m_kItemCount) == 12);
    for (unsigned i = 0; i < map.m_uiHashSize; ++i) {
        while (auto* entry = map.m_ppkHashTable[i]) {
            map.m_ppkHashTable[i] = entry->m_pkNext;
            map.ClearValue(entry);
            map.DeleteItem(entry);
        }
    }
    map.m_kItemCount.m_uiCount = 0;
}
