#pragma once

#include "NiTPointerMap.h"
#include <cassert>

// Isolated tests only. Force collisions in bucket 1 and use two local nodes.
// CopyMemberData itself, including lookup and chain maintenance, is production.
class NiObject;
using CloneTestMap = NiTPointerMap<NiObject*, NiObject*>;
using CloneTestBase = NiTMapBase<NiTPointerAllocator<unsigned>, NiObject*, NiObject*>;
using CloneTestEntry = CloneTestBase::EntryType;

template<> inline CloneTestBase::NiTMapBase(unsigned size)
    : m_uiHashSize(size), m_ppkHashTable(nullptr), m_kItemCount{} {}
template<> inline CloneTestBase::~NiTMapBase() {}
template<> inline unsigned CloneTestBase::KeyToHashIndex(NiObject*) const { return 1; }
template<> inline bool CloneTestBase::IsKeysEqual(NiObject* a, NiObject* b) const { return a == b; }
template<> inline void CloneTestBase::SetValue(CloneTestEntry* item, NiObject* key, NiObject* value)
{
    item->m_key = key;
    item->m_val = value;
}
template<> inline void CloneTestBase::ClearValue(CloneTestEntry*) { assert(false); }
template<> inline CloneTestMap::NiTPointerMap(unsigned size) : CloneTestBase(size) {}
template<> inline CloneTestMap::~NiTPointerMap() {}
template<> inline CloneTestEntry* CloneTestMap::NewItem() { assert(false); return nullptr; }
template<> inline void CloneTestMap::DeleteItem(CloneTestEntry*) { assert(false); }

class CloneTestTable final : public CloneTestMap {
public:
    CloneTestEntry entries[2]{};
    CloneTestEntry* buckets[2]{};
    unsigned allocated = 0, assigned = 0;
    mutable unsigned comparisons = 0;
    mutable NiObject* key = nullptr;

    CloneTestTable() : CloneTestMap(2) { m_ppkHashTable = buckets; }
    unsigned KeyToHashIndex(NiObject* source) const override { key = source; return 1; }
    bool IsKeysEqual(NiObject* a, NiObject* b) const override {
        assert(a == key);
        ++comparisons;
        return a == b;
    }
    CloneTestEntry* NewItem() override {
        assert(allocated < 2 && allocated == m_kItemCount.m_uiCount);
        return &entries[allocated++];
    }
    void SetValue(CloneTestEntry* item, NiObject* source, NiObject* dest) override {
        assert(item == &entries[assigned] && key == source && assigned == m_kItemCount.m_uiCount);
        ++assigned;
        CloneTestBase::SetValue(item, source, dest);
    }
};
