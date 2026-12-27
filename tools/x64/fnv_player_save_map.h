#pragma once
#include <cstddef>
#include "NiTMap.h"
#include "NiTMapIteration.inl"

using FnvPlayerSaveMap = NiTMap<unsigned int, unsigned char>;
static_assert(sizeof(FnvPlayerSaveMap) == 16);
static_assert(offsetof(FnvPlayerSaveMap, m_uiHashSize) == 4);
static_assert(offsetof(FnvPlayerSaveMap, m_ppkHashTable) == 8);
static_assert(offsetof(FnvPlayerSaveMap, m_kItemCount) == 12);
static_assert(offsetof(FnvPlayerSaveMap::EntryType, m_pkNext) == 0);
static_assert(offsetof(FnvPlayerSaveMap::EntryType, m_key) == 4);
static_assert(offsetof(FnvPlayerSaveMap::EntryType, m_val) == 8);
