// 0106B52C / 0106B54C: same DFALL policies, distinct mesh and cell keys.
// Both maps own NiPointer<NiNode> values, not the keys. The table uses
// Gamebryo storage; 006C72F0 and 00659080 use game new/delete for entries.
#include "fnv_win32_nav_render.h"
#include "NiTMapStorage.inl"

using MeshNodes = NiTMapBase<DFALL<NiTMapItem<NavMesh*, NiPointer<NiNode>>>, NavMesh*, NiPointer<NiNode>>;
using CellNodes = NiTMapBase<DFALL<NiTMapItem<TESObjectCELL*, NiPointer<NiNode>>>, TESObjectCELL*, NiPointer<NiNode>>;
static_assert(sizeof(MeshNodes::EntryType) == 12 && sizeof(CellNodes::EntryType) == 12);

template<> MeshNodes::NiTMapBase(unsigned size) : m_uiHashSize(size)
{
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<EntryType**>(_NiMalloc_00aa1070(size * sizeof(EntryType*)));
    for (unsigned i = 0; i < size; ++i)
        m_ppkHashTable[i] = nullptr;
}
template<> CellNodes::NiTMapBase(unsigned size) : m_uiHashSize(size)
{
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<EntryType**>(_NiMalloc_00aa1070(size * sizeof(EntryType*)));
    for (unsigned i = 0; i < size; ++i)
        m_ppkHashTable[i] = nullptr;
}
// 006C72F0 and 00659140 call the same nullable allocator pair as
// InitSDM and KillSDM (00401000 / 00401030), not throwing CRT new.
template<class Item> static Item* NewRenderItem()
{
    void* p = FnvMemory::Allocate(sizeof(Item));
    return p ? ::new (p) Item : nullptr;
}
template<class Item> static void DeleteRenderItem(Item* item)
{
    item->m_val = nullptr; // 00691A30
    item->~Item();
    FnvMemory::Free(item);
}
using MeshMap = NiTMap<NavMesh*, NiPointer<NiNode>>;
using CellMap = NiTMap<TESObjectCELL*, NiPointer<NiNode>>;
template<> MeshNodes::EntryType* MeshMap::NewItem() { return NewRenderItem<MeshNodes::EntryType>(); }
template<> CellNodes::EntryType* CellMap::NewItem() { return NewRenderItem<CellNodes::EntryType>(); }
template<> void MeshMap::DeleteItem(MeshNodes::EntryType* item) { DeleteRenderItem(item); }
template<> void CellMap::DeleteItem(CellNodes::EntryType* item) { DeleteRenderItem(item); }
template class NiTMap<NavMesh*, NiPointer<NiNode>>;
template class NiTMap<TESObjectCELL*, NiPointer<NiNode>>;

FUN_006a2a20* DAT_011d6e2c = nullptr;
void* FUN_006a2a20::operator new(size_t bytes) noexcept { return FnvMemory::Allocate(bytes); }
void FUN_006a2a20::operator delete(void* p) noexcept { FnvMemory::Free(p); }

// @fnv 0x006a3580
FUN_006a2a20::~FUN_006a2a20()
{
    for (unsigned i = 0; i < 17; ++i)
    {
        lineMaterials[i] = nullptr;
        pointMaterials[i] = nullptr;
        shapes[i] = nullptr;
    }
    // Member destruction drains cells, meshes, alpha, state, then scene refs.
}

// @fnv 0x006a61b0
void FUN_006a2a20::NavMeshRender_Update()
{
    if (lines && lines->m_pkParent)
        lines->m_pkParent->RemoveObject(lines);
    if (points && points->m_pkParent)
        points->m_pkParent->RemoveObject(points);
    lines = nullptr;
    points = nullptr;
}
