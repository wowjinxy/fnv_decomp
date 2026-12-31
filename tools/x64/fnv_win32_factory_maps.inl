// PC E92CF0: both maps use 12-byte pooled nodes. Shaders own their keys;
// libraries own one reference to the value and borrow its name.
#include "fnv_ni_stricmp.h"
#include "NiTMapStorage.inl"
#include <cstring>

using ShaderLibraryValue = NiPointer<NiShaderLibrary>;
using ShaderPool = NiTPointerMap<const char*, NiShader*>;
using ShaderLibraryPool = NiTPointerMap<const char*, ShaderLibraryValue>;
static_assert(sizeof(ShaderStringMap) == 20 && sizeof(ShaderLibraryStringMap) == 20);
static_assert(sizeof(ShaderMapBase::EntryType) == 12 && sizeof(ShaderLibraryMapBase::EntryType) == 12);
static_assert(offsetof(ShaderStringMap, m_bCopy) == 16 && offsetof(ShaderLibraryStringMap, m_bCopy) == 16);

// A642A0 belongs to nitstringmap.inl, A53C30/E91FD0 to nitmapbase.inl.
// E92910 and the library key teardown are defined in the factory unit.
template<> void ShaderMapBase::SetAt(const char*, NiShader*);
template<> bool ShaderMapBase::GetAt(const char*, NiShader*&) const;
template<> bool ShaderMapBase::RemoveAt(const char*);
template<> void ShaderLibraryStringTemplateMap::SetValue(EntryType*, const char*, ShaderLibraryValue) throw();
template<> ShaderLibraryStringTemplateMap::~NiTStringTemplateMap();

template<> inline ShaderLibraryValue::NiPointer() : m_pObject(nullptr) {}
template<> inline ShaderLibraryValue::NiPointer(NiShaderLibrary* library) : m_pObject(library)
{
    if (library)
        FnvWin32InterlockedIncrement(reinterpret_cast<volatile long*>(&reinterpret_cast<NiRefObject*>(library)->m_uiRefCount));
}
template<> inline ShaderLibraryValue::NiPointer(const NiPointer& other) : NiPointer(other.m_pObject) {}

template<class Node> static Node** FactoryBuckets(unsigned count)
{
    const auto bytes = count * sizeof(Node*);
    auto** buckets = static_cast<Node**>(_NiMalloc_00aa1070(bytes));
    std::memset(buckets, 0, bytes);
    return buckets;
}
template<> ShaderMapBase::NiTMapBase(unsigned size)
    : m_uiHashSize(size), m_ppkHashTable(FactoryBuckets<EntryType>(size)), m_kItemCount{} {}
template<> ShaderLibraryMapBase::NiTMapBase(unsigned size)
    : m_uiHashSize(size), m_ppkHashTable(FactoryBuckets<EntryType>(size)), m_kItemCount{} {}

template<class K, class V>
NiTPointerMap<K,V>::NiTPointerMap(unsigned n) : NiTMapBase<NiTPointerAllocator<unsigned>, K, V>(n) {}
template<class K, class V>
NiTPointerMap<K,V>::~NiTPointerMap() { this->RemoveAll(); }

template<class K, class V>
NiTMapItem<K, V>* NiTPointerMap<K,V>::NewItem()
{
    using Node = NiTMapItem<K,V>;
    static_assert(sizeof(Node) == 12);
    return ::new (this->m_kItemCount.Allocate()) Node{};
}
template<class K, class V>
void NiTPointerMap<K,V>::DeleteItem(NiTMapItem<K,V>* item)
{
    using Node = NiTMapItem<K,V>;
    item->m_val = V{};
    item->~Node();
    this->m_kItemCount.Deallocate(item);
}

template<class P, class V>
NiTStringTemplateMap<P,V>::NiTStringTemplateMap(unsigned n, bool copy) : P(n), m_bCopy(copy) {}
template<> ShaderStringTemplateMap::~NiTStringTemplateMap()
{
    if (m_bCopy)
        for (unsigned i = 0; i < m_uiHashSize; ++i)
            for (auto* item = m_ppkHashTable[i]; item; item = item->m_pkNext)
                _NiFree_00aa10f0(const_cast<char*>(item->m_key));
}
template<class V>
NiTStringPointerMap<V>::NiTStringPointerMap(unsigned n, bool copy)
    : NiTStringTemplateMap<NiTPointerMap<const char*, V>, V>(n, copy) {}
template<class V> NiTStringPointerMap<V>::~NiTStringPointerMap() = default;

// A4D6D0 hashes the signed bytes as supplied; B7FCE0 compares without case.
template<class P, class V>
unsigned NiTStringTemplateMap<P,V>::KeyToHashIndex(const char* key) const
{
    unsigned hash = 0;
    for (; *key; ++key)
        hash = 33 * hash + static_cast<signed char>(*key);
    return hash % this->m_uiHashSize;
}
template<class P, class V>
bool NiTStringTemplateMap<P,V>::IsKeysEqual(const char* a, const char* b) const
{
    return NiStricmp(a, b) == 0;
}
template<> void ShaderStringTemplateMap::SetValue(EntryType* item, const char* key, NiShader* value)
{
    if (m_bCopy) {
        const auto bytes = std::strlen(key) + 1;
        auto* copy = static_cast<char*>(_NiMalloc_00aa1070(bytes));
        std::memcpy(copy, key, bytes);
        key = copy;
    }
    item->m_key = key;
    item->m_val = value;
}
template<class P, class V>
void NiTStringTemplateMap<P,V>::ClearValue(NiTMapItem<const char*, V>* item)
{
    if (m_bCopy)
        _NiFree_00aa10f0(const_cast<char*>(item->m_key));
}

// E927F0: replace a borrowed key before releasing the old library.
template<> void ShaderLibraryMapBase::SetAt(const char* key, ShaderLibraryValue library)
{
    const unsigned bucket = KeyToHashIndex(key);
    for (auto* item = m_ppkHashTable[bucket]; item; item = item->m_pkNext) {
        if (IsKeysEqual(key, item->m_key)) {
            if (!static_cast<ShaderLibraryStringTemplateMap*>(this)->m_bCopy)
                item->m_key = key;
            item->m_val = library;
            return;
        }
    }
    auto* item = ::new (m_kItemCount.Allocate()) EntryType{};
    SetValue(item, key, library);
    item->m_pkNext = m_ppkHashTable[bucket];
    m_ppkHashTable[bucket] = item;
    ++m_kItemCount.m_uiCount;
}

template<class Map> static Map* CreateFactoryMap(unsigned size, bool copy)
{
    void* storage = g_memoryManager.Allocate(sizeof(Map));
    return storage ? ::new (storage) Map(size, copy) : nullptr;
}
template<class Map> static void DestroyFactoryMap(void* storage)
{
    if (storage) {
        static_cast<Map*>(storage)->~Map();
        g_memoryManager.Deallocate(storage);
    }
}
