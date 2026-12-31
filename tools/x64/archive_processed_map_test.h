#pragma once
#include "NiTPointerMap.h"
#include <cassert>

using TrackProcessMap = NiTPointerMap<const NiObject*, bool>;
using TrackProcessBase = NiTMapBase<NiTPointerAllocator<unsigned>, const NiObject*, bool>;
using TrackProcessEntry = TrackProcessBase::EntryType;
template<> TrackProcessBase::NiTMapBase(unsigned size)
    : m_uiHashSize(size), m_ppkHashTable(nullptr), m_kItemCount{} {}
template<> TrackProcessBase::~NiTMapBase() {}
template<> unsigned TrackProcessBase::KeyToHashIndex(const NiObject*) const { return 0; }
template<> bool TrackProcessBase::IsKeysEqual(const NiObject* a, const NiObject* b) const { return a == b; }
template<> void TrackProcessBase::SetValue(TrackProcessEntry* entry, const NiObject* key, bool value)
{
    entry->m_key = key;
    entry->m_val = value;
}
template<> void TrackProcessBase::ClearValue(TrackProcessEntry*) { assert(false); }
template<> TrackProcessMap::NiTPointerMap(unsigned size) : TrackProcessBase(size) {}
template<> TrackProcessMap::~NiTPointerMap() {}
template<> TrackProcessEntry* TrackProcessMap::NewItem() { assert(false); return nullptr; }
template<> void TrackProcessMap::DeleteItem(TrackProcessEntry*) { assert(false); }
struct TrackProcessed final : TrackProcessMap
{
    TrackProcessEntry processed{};
    TrackProcessEntry* bucket = nullptr;
    TrackProcessed() : TrackProcessMap(1) { m_ppkHashTable = &bucket; }
    TrackProcessEntry* NewItem() override { assert(!bucket); return &processed; }
};
