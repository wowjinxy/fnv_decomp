#pragma once
#include "NiTMapStorage.inl"

// E94AB0 / E957B0: all three sets of buckets use raw Gamebryo storage.
// Only the entries use NiTPointerAllocator; the values have separate owners.
template<class V>
static void initializeGeometryMap(NiTMapBase<NiTPointerAllocator<unsigned>, unsigned, V>& map, unsigned n)
{
    using Item = NiTMapItem<unsigned, V>;
    map.m_uiHashSize = n;
    map.m_kItemCount.m_uiCount = 0;
    map.m_ppkHashTable = static_cast<Item**>(_NiMalloc_00aa1070(n * sizeof(Item*)));
    for (unsigned i = 0; i < n; ++i)
        map.m_ppkHashTable[i] = nullptr;
}

template<class K, class V>
NiTPointerMap<K, V>::NiTPointerMap(unsigned n)
    : NiTMapBase<NiTPointerAllocator<unsigned>, K, V>(n) {}
template<class K, class V>
NiTPointerMap<K, V>::~NiTPointerMap() { this->RemoveAll(); }
template<class K, class V>
NiTMapItem<K, V>* NiTPointerMap<K, V>::NewItem()
{
    return ::new (this->m_kItemCount.Allocate()) NiTMapItem<K, V>;
}
template<class K, class V>
void NiTPointerMap<K, V>::DeleteItem(NiTMapItem<K, V>* item)
{
    item->m_val = nullptr;
    item->~NiTMapItem();
    this->m_kItemCount.Deallocate(item);
}
