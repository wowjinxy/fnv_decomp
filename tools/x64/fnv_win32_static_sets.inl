// E94AB0 / E94890: 37 raw buckets; entries belong to the Gamebryo
// pointer pool. Purge owns the values, not the map policy.
#include "NiTMapStorage.inl"

template<> GeometryMapBase::NiTMapBase(unsigned n) : m_uiHashSize(n)
{
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<GeometryMapItem**>(_NiMalloc_00aa1070(n * sizeof(GeometryMapItem*)));
    for (unsigned i = 0; i < n; ++i)
        m_ppkHashTable[i] = nullptr;
}

using StaticSets = NiTPointerMap<unsigned, NiVBSet*>;
template<> StaticSets::NiTPointerMap(unsigned n) : GeometryMapBase(n) {}
template<> StaticSets::~NiTPointerMap() { RemoveAll(); }
template<> GeometryMapItem* StaticSets::NewItem()
{
    return ::new (m_kItemCount.Allocate()) GeometryMapItem;
}
template<> void StaticSets::DeleteItem(GeometryMapItem* item)
{
    item->m_val = nullptr;
    item->~GeometryMapItem();
    m_kItemCount.Deallocate(item);
}

NiStaticGeometryGroup::NiStaticGeometryGroup() : m_kSets(37) {}
NiStaticGeometryGroup::~NiStaticGeometryGroup() { Purge(); }

// E946B0: unlink each entry before releasing its set and COM references.
void NiStaticGeometryGroup::Purge()
{
    for (unsigned i = 0; i < m_kSets.m_uiHashSize; ++i) {
        while (auto* node = m_kSets.m_ppkHashTable[i]) {
            auto* set = node->m_val;
            m_kSets.RemoveAt(node->m_key);
            delete set;
        }
    }
}
