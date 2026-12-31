// Include once in the owning unit after naming its FnvPooledValue.
// Both specializations use the PC 12-byte pointer pool and A642A0 SetAt.
#include "NiTStringPointerMap.h"
#include "fnv_ni_stricmp.h"
#include "NiTMapStorage.inl"
#include <cstddef>
#include <cstring>

using FnvPooledBase = NiTMapBase<NiTPointerAllocator<unsigned>, const char*, FnvPooledValue>;
using FnvPointerPoolMap = NiTPointerMap<const char*, FnvPooledValue>;
using FnvPooledStrings = NiTStringTemplateMap<FnvPointerPoolMap, FnvPooledValue>;
using FnvPooledMap = NiTStringPointerMap<FnvPooledValue>;
using FnvPooledNode = FnvPooledBase::EntryType;
static_assert(sizeof(FnvPooledMap) == 0x14 && sizeof(FnvPooledNode) == 12);
static_assert(offsetof(FnvPooledMap, m_uiHashSize) == 4 && offsetof(FnvPooledMap, m_ppkHashTable) == 8);
static_assert(offsetof(FnvPooledMap, m_kItemCount) == 12 && offsetof(FnvPooledMap, m_bCopy) == 16);

// Only reuse the generic chain operations. This isn't the DFALL node policy.
template<> FnvPooledBase::NiTMapBase(unsigned size) : m_uiHashSize(size), m_kItemCount{}
{
    m_ppkHashTable = static_cast<FnvPooledNode**>(_NiMalloc_00aa1070(size * sizeof(FnvPooledNode*)));
    std::memset(m_ppkHashTable, 0, size * sizeof(FnvPooledNode*));
}
template<> FnvPointerPoolMap::NiTPointerMap(unsigned size) : FnvPooledBase(size) {}
template<> FnvPointerPoolMap::~NiTPointerMap() { RemoveAll(); }

template<> FnvPooledNode* FnvPointerPoolMap::NewItem()
{
    return ::new (m_kItemCount.Allocate()) FnvPooledNode;
}
template<> void FnvPointerPoolMap::DeleteItem(FnvPooledNode* node)
{
    node->m_val = nullptr;
    node->~FnvPooledNode();
    m_kItemCount.Deallocate(node);
}

template<> FnvPooledStrings::NiTStringTemplateMap(unsigned size, bool copy)
    : FnvPointerPoolMap(size), m_bCopy(copy) {}
template<> FnvPooledStrings::~NiTStringTemplateMap()
{
    // E93540: on direct destruction drop all owned keys before the
    // pointer-map destructor drains nodes with the base ClearValue.
    if (m_bCopy)
        for (unsigned i = 0; i < m_uiHashSize; ++i)
            for (auto* node = m_ppkHashTable[i]; node; node = node->m_pkNext)
                _NiFree_00aa10f0(const_cast<char*>(node->m_key));
}
template<> FnvPooledMap::NiTStringPointerMap(unsigned size, bool copy) : FnvPooledStrings(size, copy) {}
template<> FnvPooledMap::~NiTStringPointerMap() = default;

// 010F0F50 and 01096260: A4D6D0 hashes signed bytes as stored; B7FCE0
// uses NiStricmp. Only the shader callers fold case before hashing.
template<> unsigned FnvPooledStrings::KeyToHashIndex(const char* key) const
{
    unsigned hash = 0;
    for (; *key; ++key)
        hash = 33 * hash + static_cast<signed char>(*key);
    return hash % m_uiHashSize;
}
template<> bool FnvPooledStrings::IsKeysEqual(const char* a, const char* b) const
{
    return NiStricmp(a, b) == 0;
}
template<> void FnvPooledStrings::SetValue(FnvPooledNode* node, const char* key, FnvPooledValue value)
{
    if (m_bCopy) {
        const unsigned bytes = std::strlen(key) + 1;
        auto* copy = static_cast<char*>(_NiMalloc_00aa1070(bytes));
        std::memcpy(copy, key, bytes);
        key = copy;
    }
    node->m_key = key;
    node->m_val = value;
}
template<> void FnvPooledStrings::ClearValue(FnvPooledNode* node)
{
    if (m_bCopy)
        _NiFree_00aa10f0(const_cast<char*>(node->m_key));
}

// A642A0 / A64310: update the key pointer only for non-copying maps.
template<> void FnvPooledBase::SetAt(const char* key, FnvPooledValue value)
{
    const unsigned bucket = KeyToHashIndex(key);
    for (auto* node = m_ppkHashTable[bucket]; node; node = node->m_pkNext) {
        if (IsKeysEqual(key, node->m_key)) {
            if (!static_cast<FnvPooledStrings*>(this)->m_bCopy)
                node->m_key = key;
            node->m_val = value;
            return;
        }
    }
    auto* node = ::new (m_kItemCount.Allocate()) FnvPooledNode;
    SetValue(node, key, value);
    node->m_pkNext = m_ppkHashTable[bucket];
    m_ppkHashTable[bucket] = node;
    ++m_kItemCount.m_uiCount;
}
