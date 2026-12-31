// 0126FA14 holds creators, not compiled shaders (0126FA10 is the factory).
#include "fnv_win32_creator_map.h"
#include "fnv_ni_stricmp.h"
#include "NiTMapStorage.inl"
#include <cstddef>
#include <cstring>

// The separate shader cache has its own A642A0 specialization in
// nitstringmap.inl. Do not instantiate the generic insertion over it.
class NiShader;
template<> void NiTMapBase<NiTPointerAllocator<unsigned>, const char*, NiShader*>::SetAt(
    const char*, NiShader*);

using CreatorValue = NiD3DShaderProgramCreator*;
using CreatorBase = NiTMapBase<NiTPointerAllocator<unsigned>, const char*, CreatorValue>;
using CreatorPool = NiTPointerMap<const char*, CreatorValue>;
using CreatorStrings = NiTStringTemplateMap<CreatorPool, CreatorValue>;
using CreatorNode = CreatorBase::EntryType;
static_assert(sizeof(CreatorMap) == 0x14 && sizeof(CreatorNode) == 12);
static_assert(offsetof(CreatorMap, m_uiHashSize) == 4 && offsetof(CreatorMap, m_ppkHashTable) == 8);
static_assert(offsetof(CreatorMap, m_kItemCount) == 12 && offsetof(CreatorMap, m_bCopy) == 16);

CreatorMap* NiD3DShaderProgramFactory_ms_pkShaderCreators = nullptr;

// Only reuse the generic chain operations. This isn't the DFALL node policy.
template<> CreatorBase::NiTMapBase(unsigned size) : m_uiHashSize(size), m_kItemCount{}
{
    m_ppkHashTable = static_cast<CreatorNode**>(_NiMalloc_00aa1070(size * sizeof(CreatorNode*)));
    std::memset(m_ppkHashTable, 0, size * sizeof(CreatorNode*));
}
template<> CreatorPool::NiTPointerMap(unsigned size) : CreatorBase(size) {}
template<> CreatorPool::~NiTPointerMap() { RemoveAll(); }

template<> CreatorNode* CreatorPool::NewItem()
{
    return ::new (m_kItemCount.Allocate()) CreatorNode;
}
template<> void CreatorPool::DeleteItem(CreatorNode* node)
{
    node->m_val = nullptr;
    node->~CreatorNode();
    m_kItemCount.Deallocate(node);
}

template<> CreatorStrings::NiTStringTemplateMap(unsigned size, bool copy)
    : CreatorPool(size), m_bCopy(copy) {}
template<> CreatorStrings::~NiTStringTemplateMap()
{
    // E93540: on direct destruction drop all owned keys before the
    // pointer-map destructor drains nodes with the base ClearValue.
    if (m_bCopy)
        for (unsigned i = 0; i < m_uiHashSize; ++i)
            for (auto* node = m_ppkHashTable[i]; node; node = node->m_pkNext)
                _NiFree_00aa10f0(const_cast<char*>(node->m_key));
}
template<> CreatorMap::NiTStringPointerMap(unsigned size, bool copy) : CreatorStrings(size, copy) {}
template<> CreatorMap::~NiTStringPointerMap() = default;

// 010F0F50: A4D6D0 hashes signed bytes as stored. Both registration
// and lookup fold case before hashing. B7FCE0 still uses NiStricmp.
template<> unsigned CreatorStrings::KeyToHashIndex(const char* key) const
{
    unsigned hash = 0;
    for (; *key; ++key)
        hash = 33 * hash + static_cast<signed char>(*key);
    return hash % m_uiHashSize;
}
template<> bool CreatorStrings::IsKeysEqual(const char* a, const char* b) const
{
    return NiStricmp(a, b) == 0;
}
template<> void CreatorStrings::SetValue(CreatorNode* node, const char* key, CreatorValue creator)
{
    if (m_bCopy) {
        const unsigned bytes = std::strlen(key) + 1;
        auto* copy = static_cast<char*>(_NiMalloc_00aa1070(bytes));
        std::memcpy(copy, key, bytes);
        key = copy;
    }
    node->m_key = key;
    node->m_val = creator;
}
template<> void CreatorStrings::ClearValue(CreatorNode* node)
{
    if (m_bCopy)
        _NiFree_00aa10f0(const_cast<char*>(node->m_key));
}

// A642A0 / A64310: update the key pointer only for non-copying maps.
template<> void CreatorBase::SetAt(const char* key, CreatorValue creator)
{
    const unsigned bucket = KeyToHashIndex(key);
    for (auto* node = m_ppkHashTable[bucket]; node; node = node->m_pkNext) {
        if (IsKeysEqual(key, node->m_key)) {
            if (!static_cast<CreatorStrings*>(this)->m_bCopy)
                node->m_key = key;
            node->m_val = creator;
            return;
        }
    }
    auto* node = ::new (m_kItemCount.Allocate()) CreatorNode;
    SetValue(node, key, creator);
    node->m_pkNext = m_ppkHashTable[bucket];
    m_ppkHashTable[bucket] = node;
    ++m_kItemCount.m_uiCount;
}

// @fnv 0x00e93d80
void __cdecl CreateCreatorMap()
{
    void* memory = g_memoryManager.Allocate(sizeof(CreatorMap));
    NiD3DShaderProgramFactory_ms_pkShaderCreators = memory ? ::new (memory) CreatorMap(37, true) : nullptr;
}
