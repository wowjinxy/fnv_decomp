#pragma once
#include "NiTPointerMap.h"
#include <cstddef>

// 0107D9C4: NiTPointerMap<int, unsigned>, not an owning sound-handle map.
using ImpactTimeMap = NiTPointerMap<int, unsigned>;
using ImpactTimeBase = NiTMapBase<NiTPointerAllocator<unsigned>, int, unsigned>;
using ImpactTimeItem = ImpactTimeBase::EntryType;
static_assert(sizeof(ImpactTimeMap) == 0x10 && sizeof(ImpactTimeItem) == 12);
static_assert(offsetof(ImpactTimeMap, m_uiHashSize) == 4);
static_assert(offsetof(ImpactTimeMap, m_ppkHashTable) == 8);
static_assert(offsetof(ImpactTimeMap, m_kItemCount) == 12);
extern ImpactTimeMap g_011dd948;
