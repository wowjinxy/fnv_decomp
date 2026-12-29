// PC 01065870: BSTCaseInsensitiveStringMap<NiPointer<BSFaceGenModelMap::Entry>>.
// The value holds an entry, not the model pointer stored at entry + 8.
#include <cctype>
#include <cstring>
#include "NiTMapStorage.inl"
#include "BSFaceGenModel.h"
#include "BSFaceGenModelMap.h"

NiPointer<BSFaceGenModel>::NiPointer(BSFaceGenModel* model) : m_pObject(model)
{
    if (model) model->IncRefCount();
}
NiPointer<BSFaceGenModel>::~NiPointer()
{
    if (m_pObject) m_pObject->DecRefCount();
}
NiPointer<BSFaceGenModel>& NiPointer<BSFaceGenModel>::operator=(BSFaceGenModel* model)
{
    if (m_pObject != model)
    {
        if (m_pObject) m_pObject->DecRefCount();
        m_pObject = model;
        if (model) model->IncRefCount();
    }
    return *this;
}
NiPointer<BSFaceGenModel>::operator BSFaceGenModel*() const { return m_pObject; }
BSFaceGenModel* NiPointer<BSFaceGenModel>::operator->() const { return m_pObject; }

class BSFaceGenModelMap::Entry : public NiRefObject
{
public:
    NiPointer<BSFaceGenModel> model;
    unsigned lastUse;
    Entry() : model(nullptr) {}
};
using FaceEntry = BSFaceGenModelMap::Entry;
using FacePtr = NiPointer<FaceEntry>;
using FaceItem = NiTMapItem<const char*, FacePtr>;
using FaceBase = NiTMapBase<DFALL<FaceItem>, const char*, FacePtr>;
using FaceMap = NiTMap<const char*, FacePtr>;
using FaceStrings = NiTStringTemplateMap<FaceMap, FacePtr>;
static_assert(sizeof(FaceEntry) == 0x10 && offsetof(FaceEntry, model) == 8);
static_assert(sizeof(FaceItem) == 12 && offsetof(FaceItem, m_val) == 8);

template<> FaceBase::NiTMapBase(unsigned size) : m_uiHashSize(size), m_kItemCount{}
{
    m_ppkHashTable = static_cast<FaceItem**>(_NiMalloc_00aa1070(size * sizeof(FaceItem*)));
    if (!m_ppkHashTable)
        throw std::bad_alloc();
    std::memset(m_ppkHashTable, 0, size * sizeof(FaceItem*));
}

// Map nodes use the game heap, but the key copy and buckets use NiMalloc.
template<> FaceItem* FaceMap::NewItem()
{
    auto* storage = FnvMemory::Allocate(sizeof(FaceItem));
    if (!storage)
        throw std::bad_alloc();
    return ::new (storage) FaceItem;
}
template<> void FaceMap::DeleteItem(FaceItem* item)
{
    item->m_val = nullptr;
    item->~FaceItem();
    FnvMemory::Free(item);
}

template<> FaceStrings::NiTStringTemplateMap(unsigned size, bool copy)
    : FaceMap(size), m_bCopy(copy) {}
template<> FaceStrings::~NiTStringTemplateMap() { RemoveAll(); }
template<> NiTStringMap<FacePtr>::NiTStringMap(unsigned size, bool copy) : FaceStrings(size, copy) {}
template<> BSTCaseInsensitiveStringMap<FacePtr>::BSTCaseInsensitiveStringMap(unsigned size, bool copy)
    : NiTStringMap<FacePtr>(size, copy) {}

static unsigned FaceKeyHash(const char* key, bool foldCase, unsigned count)
{
    unsigned hash = 0;
    for (auto p = reinterpret_cast<const unsigned char*>(key); *p; ++p)
        hash = 33 * hash + static_cast<signed char>(foldCase ? std::tolower(*p) : *p);
    return hash % count;
}
template<> unsigned FaceStrings::KeyToHashIndex(const char* key) const
{
    return FaceKeyHash(key, false, m_uiHashSize);
}
template<> bool FaceStrings::IsKeysEqual(const char* a, const char* b) const
{
    return std::strcmp(a, b) == 0;
}
template<> unsigned BSTCaseInsensitiveStringMap<FacePtr>::KeyToHashIndex(const char* key) const
{
    return FaceKeyHash(key, true, m_uiHashSize);
}
template<> bool BSTCaseInsensitiveStringMap<FacePtr>::IsKeysEqual(const char* a, const char* b) const
{
    return _stricmp(a, b) == 0;
}
template<> void FaceStrings::SetValue(FaceItem* item, const char* key, FacePtr value)
{
    if (m_bCopy)
    {
        unsigned bytes = std::strlen(key) + 1;
        auto copy = static_cast<char*>(_NiMalloc_00aa1070(bytes));
        if (!copy)
            throw std::bad_alloc();
        std::memcpy(copy, key, bytes);
        key = copy;
    }
    item->m_key = key;
    item->m_val = value;
}
template<> void FaceStrings::ClearValue(FaceItem* item)
{
    if (m_bCopy)
        _NiFree_00aa10f0(const_cast<char*>(item->m_key));
}

// @fnv 0x0064fd80
BSFaceGenModelMap::BSFaceGenModelMap()
    : kMap(37, true), limits{0x10000000, 0x10000000}, bHasData(false) {}
BSFaceGenModelMap::~BSFaceGenModelMap() = default;
