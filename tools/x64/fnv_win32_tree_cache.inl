// PC 01066434: the bucket operations match the scalar maps, but these
// nodes use the Gamebryo pointer pool and each value owns a one-slot array.
#include "NiTPointerMap.h"
#include "NiTMapStorage.inl"
#include "fnv_win32_tree_lock.h"

using TreeSlots = NiPointer<BSTreeModel>*;
using TreeMapBase = NiTMapBase<NiTPointerAllocator<unsigned>, TESObjectTREE*, TreeSlots>;
using TreeMap = NiTPointerMap<TESObjectTREE*, TreeSlots>;
using TreeEntry = TreeMapBase::EntryType;
static_assert(sizeof(TreeMap) == 16 && sizeof(TreeEntry) == 12 && sizeof(NiPointer<BSTreeModel>) == 4,
              "Win32 tree cache layout");

template<> TreeMapBase::NiTMapBase(unsigned buckets) : m_uiHashSize(buckets)
{
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<TreeEntry**>(_NiMalloc_00aa1070(buckets * sizeof(TreeEntry*)));
    for (unsigned i = 0; i < buckets; ++i)
        m_ppkHashTable[i] = nullptr;
}
template<> TreeMap::NiTPointerMap(unsigned buckets) : TreeMapBase(buckets) {}
template<> TreeMap::~NiTPointerMap() { RemoveAll(); }
template<> TreeEntry* TreeMap::NewItem()
{
    return static_cast<TreeEntry*>(m_kItemCount.Allocate());
}
template<> void TreeMap::DeleteItem(TreeEntry* entry)
{
    entry->m_val = nullptr;
    m_kItemCount.Deallocate(entry);
}

// @fnv 0x006649c0
TreeSlots BSTreeManager::GetEntry(TESObjectTREE* tree)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TREEART, true,
        "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\SpeedTree\\BSTreeManager.cpp", 216);
    if (!tree)
        return nullptr;
    if (!pModelMap)
        pModelMap = new (std::nothrow) TreeMap(37);
    TreeSlots slots = nullptr;
    if (!pModelMap->GetAt(tree, slots))
    {
        slots = new (std::nothrow) NiPointer<BSTreeModel>[1];
        pModelMap->SetAt(tree, slots);
    }
    return slots;
}

// PC 00664cd0 reads the singleton again after calls that may release a model.
static TreeMap*& TreeCache()
{
    return static_cast<BSTreeManager*>(BSTreeManager_GetInstance(true))->pModelMap;
}

void __cdecl BSTreeManager_ClearModelCache(bool managerOnly)
{
    if (!TreeCache())
        return;
    g_011d5cc0.Enter();
    for (void* it = TreeCache()->GetFirstPos(); it;)
    {
        TESObjectTREE* tree;
        TreeSlots slots;
        TreeCache()->GetNext(it, tree, slots);
        if (managerOnly)
        {
            if (!slots)
                continue;
            BSTreeModel* model = slots[0];
            if (model && model->GetRefCount() > 1)
                continue;
            if (model)
                slots[0] = nullptr;
        }
        delete[] slots;
        if (managerOnly)
        {
            TreeCache()->RemoveAt(tree);
            it = TreeCache()->GetFirstPos();
        }
    }
    if (!managerOnly || !TreeCache()->m_kItemCount.m_uiCount)
    {
        TreeCache()->RemoveAll();
        delete TreeCache();
        TreeCache() = nullptr;
    }
    g_011d5cc0.Leave();
}
