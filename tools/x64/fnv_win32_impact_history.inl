// PC 0083B5E0 / 0083B640 and 0083B6B0 / 0083B710. Keep bucket
// allocation separate from the pool of three-word key/time entries.
#include "fnv_win32_impact_history.h"
#include "NiTMapStorage.inl"

template<> ImpactTimeBase::NiTMapBase(unsigned buckets) : m_uiHashSize(buckets)
{
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<ImpactTimeItem**>(
        _NiMalloc_00aa1070(buckets * sizeof(ImpactTimeItem*)));
    for (unsigned i = 0; i < buckets; ++i)
        m_ppkHashTable[i] = nullptr;
}
template<> ImpactTimeMap::NiTPointerMap(unsigned buckets) : ImpactTimeBase(buckets) {}
template<> ImpactTimeMap::~NiTPointerMap() { RemoveAll(); }

template<> ImpactTimeItem* ImpactTimeMap::NewItem()
{
    return ::new (m_kItemCount.Allocate()) ImpactTimeItem;
}
template<> void ImpactTimeMap::DeleteItem(ImpactTimeItem* item)
{
    item->m_val = 0; // 00666050
    item->~ImpactTimeItem();
    m_kItemCount.Deallocate(item);
}
