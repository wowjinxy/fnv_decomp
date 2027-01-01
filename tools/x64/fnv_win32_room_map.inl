// The two virtual tables at 010ADFBC and 010ADFD8 have the same four
// scalar policies. Only the latter supplies the pooled entry operations.
#include "NiTMapStorage.inl"
#include "NiTPointerMap.h"

using AccumulatorRoomMap = NiTPointerMap<NiAVObject*, bool>;
using AccumulatorRoomEntry = AccumulatorRoomMap::EntryType;
static_assert(sizeof(AccumulatorRoomEntry) == 12);
static_assert(offsetof(AccumulatorRoomEntry, m_key) == 4);
static_assert(offsetof(AccumulatorRoomEntry, m_val) == 8);

// E72E50 tail-calls 43A010 with the allocator subobject at +C.
template<> AccumulatorRoomEntry* AccumulatorRoomMap::NewItem()
{
    return ::new (m_kItemCount.Allocate()) AccumulatorRoomEntry;
}

// B63DF0 clears the single payload byte, then recycles the node.
template<> void AccumulatorRoomMap::DeleteItem(AccumulatorRoomEntry* item)
{
    item->m_val = false;
    item->~AccumulatorRoomEntry();
    m_kItemCount.Deallocate(item);
}

// B63B10 / B63B60: call the native lock directly (no Ni owner fields).
bool BSShaderAccumulator::vf9c(unsigned object)
{
    auto* key = reinterpret_cast<NiAVObject*>(object);
    auto* lock = reinterpret_cast<CRITICAL_SECTION*>(&BSCPSharedCrit);
    EnterCriticalSection(lock);
    bool value;
    const bool found = kRoomSharedMap.GetAt(key, value);
    if (!found)
        kRoomSharedMap.SetAt(key, true);
    LeaveCriticalSection(lock);
    return !found;
}

void BSShaderAccumulator::vfa0()
{
    auto* lock = reinterpret_cast<CRITICAL_SECTION*>(&BSCPSharedCrit);
    EnterCriticalSection(lock);
    kRoomSharedMap.RemoveAll();
    LeaveCriticalSection(lock);
}
