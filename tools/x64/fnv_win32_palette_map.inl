// The 0109618C object map and 0109CA18 temporary name map share the
// 00A6E980 chain operation. Only the interned key owns a reference.
#include "NiTFixedStringMap.h"
#include "NiFixedString.h"
#include "MemoryManager.h"
#include "fnv_native_nistream.h"
#include "fnv_native_allocator.h"
#include <cstring>
#include <cstdint>
#include <new>

template<class A, class V>
NiTFixedStringMapBase<A,V>::NiTFixedStringMapBase(unsigned size)
    : m_uiHashSize(size), m_kItemCount{}
{
    const unsigned bytes = size * sizeof(EntryType*);
    m_ppkHashTable = static_cast<EntryType**>(_NiMalloc_00aa1070(bytes));
    std::memset(m_ppkHashTable, 0, bytes);
}

template<class A, class V>
NiTFixedStringMapBase<A,V>::~NiTFixedStringMapBase()
{
    RemoveAll();
    _NiFree_00aa10f0(m_ppkHashTable);
}

template<class V>
NiTFixedStringMap<V>::NiTFixedStringMap(unsigned size)
    : NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, V>>, V>(size) {}

template<class V>
NiTFixedStringMap<V>::~NiTFixedStringMap()
{
    this->RemoveAll();
}

// 00A6EF50, 00AA0330. The entries use the memory manager, unlike the buckets.
template<class V>
NiTMapItem<NiFixedString,V>* NiTFixedStringMap<V>::NewItem()
{
    using Item = NiTMapItem<NiFixedString,V>;
    static_assert(sizeof(Item) == 12);
    return ::new (MemoryManager::Instance().Allocate(sizeof(Item))) Item;
}

template<class V>
void NiTFixedStringMap<V>::DeleteItem(NiTMapItem<NiFixedString,V>* item)
{
    using Item = NiTMapItem<NiFixedString,V>;
    item->m_val = nullptr;
    item->~Item();
    MemoryManager::Instance().Deallocate(item);
}

template<class A, class V>
unsigned NiTFixedStringMapBase<A,V>::KeyToHashIndex(const NiFixedString& key) const
{
    return reinterpret_cast<std::uintptr_t>(key.m_kHandle) % m_uiHashSize;
}

template<class A, class V>
void NiTFixedStringMapBase<A,V>::SetValue(EntryType* entry, const NiFixedString& key, V value)
{
    FnvNif::AssignFixedString(entry->m_key, key);
    entry->m_val = value;
}

template<class A, class V>
bool NiTFixedStringMapBase<A,V>::GetAt(const NiFixedString& key, V& value) const
{
    for (auto* item = m_ppkHashTable[KeyToHashIndex(key)]; item; item = item->m_pkNext)
        if (key.m_kHandle == item->m_key.m_kHandle) {
            value = item->m_val;
            return true;
        }
    return false;
}

// 00AA0250: unlink before calling the virtual item deleter.
template<class A, class V>
bool NiTFixedStringMapBase<A,V>::RemoveAt(const NiFixedString& key)
{
    auto** link = &m_ppkHashTable[KeyToHashIndex(key)];
    while (*link) {
        auto* item = *link;
        if (key.m_kHandle == item->m_key.m_kHandle) {
            *link = item->m_pkNext;
            DeleteItem(item);
            --m_kItemCount.m_uiCount;
            return true;
        }
        link = &item->m_pkNext;
    }
    return false;
}

template<class A, class V>
void* NiTFixedStringMapBase<A,V>::GetFirstPos() const
{
    for (unsigned i = 0; i < m_uiHashSize; ++i)
        if (m_ppkHashTable[i])
            return m_ppkHashTable[i];
    return nullptr;
}
