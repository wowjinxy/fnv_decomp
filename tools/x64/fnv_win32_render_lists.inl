// Native PC render pass array ownership. This is the BSShaderProperty
// pass-list layout, not a tall-grass-specific constant allocation.
#include <cstddef>
#include <new>

namespace FnvRenderLists {
using Property = BSShaderProperty;
using List = Property::ShaderPassList;
using Entry = Property::ShaderPassEntry;
using Slots = NiTArray<Entry*, NiTNewInterface<Entry*>>;
static_assert(sizeof(List) == 0x14 && offsetof(List, m_uiCount) == 0x10);
static_assert(sizeof(List::PassArray) == sizeof(Slots) && sizeof(Slots) == 16);
static_assert(offsetof(List::PassArray, m_pBase) == 4 && offsetof(List::PassArray, m_usMaxSize) == 8);
static_assert(offsetof(List::PassArray, m_usSize) == 10 && offsetof(List::PassArray, m_usESize) == 12);
static_assert(offsetof(List::PassArray, m_usGrowBy) == 14);
static_assert(offsetof(Entry, m_usShaderPassType) == 4 && offsetof(Entry, m_ucPassIndex) == 11);
static_assert(offsetof(Entry, m_ppShadowSceneLights) == 12);
static_assert(offsetof(Property, iLastRenderPassState) == 0x38);
static_assert(offsetof(Property, pRenderPassList) == 0x3c && offsetof(Property, pDepthMapRenderPassList) == 0x40);
static_assert(offsetof(Property, pConstAlphaRenderPassList) == 0x44 && offsetof(Property, pLocalMapRenderPassList) == 0x48);
static_assert(offsetof(Property, pSIBlockRenderPassList) == 0x4c && offsetof(Property, pWaterFogRenderPassList) == 0x50);
static_assert(offsetof(Property, pSilhouettePassList) == 0x54);

// @fnv 0x00ba94b0
static List* Construct(void* storage, unsigned count)
{
    auto* list = ::new (storage) List;
    auto& passes = list->m_kRenderPasses;
    // BA8B80: truncate the capacity before allocating. No initial fill.
    passes.m_usMaxSize = static_cast<unsigned short>(count);
    passes.m_usSize = passes.m_usESize = 0;
    passes.m_usGrowBy = 3;
    passes.m_pBase = passes.m_usMaxSize ? static_cast<Entry**>(
        g_memoryManager.Allocate(sizeof(Entry*) * passes.m_usMaxSize)) : nullptr;
    list->m_uiCount = 0;
    // BA8D30 compares the full request against the 16-bit capacity.
    try {
        reinterpret_cast<Slots&>(passes).SetSize(count);
    } catch (...) {
        list->~List();
        throw;
    }
    return list;
}

static void Ensure(void*& slot, unsigned count)
{
    if (slot) return;
    void* storage = g_memoryManager.Allocate(sizeof(List));
    try {
        slot = storage ? Construct(storage, count) : nullptr;
    } catch (...) {
        g_memoryManager.Deallocate(storage);
        throw;
    }
}

// @fnv 0x00ba9520
static void Destroy(List* list)
{
    auto& passes = list->m_kRenderPasses;
    for (unsigned i = 0; i < passes.m_usESize; ++i) {
        auto* entry = passes.m_pBase[i];
        if (!entry) continue;
        BSShaderProperty_ReleaseStorage_00ba8cd0(reinterpret_cast<char*>(entry));
        g_memoryManager.Deallocate(entry);
    }
    list->m_uiCount = 0xffdead;
    list->~List();
}

static void Release(void*& slot)
{
    if (!slot) return;
    auto* list = static_cast<List*>(slot);
    Destroy(list);
    g_memoryManager.Deallocate(list);
    slot = nullptr;
}
}

// @fnv 0x00ba9230
// The compiler supplies the corresponding scalar deleting slot BA8E20.
BSShaderProperty::ShaderPassList::PassArray::~PassArray()
{
    g_memoryManager.Deallocate(m_pBase);
}

// @fnv 0x00baa000
void BSShaderProperty::FreeRenderPasses()
{
    using FnvRenderLists::Release;
    iLastRenderPassState = 0;
    Release(pRenderPassList);
    Release(pDepthMapRenderPassList);
    Release(pLocalMapRenderPassList);
    Release(pSIBlockRenderPassList);
    Release(pConstAlphaRenderPassList);
    Release(pWaterFogRenderPassList);
    Release(pSilhouettePassList);
}

// @fnv 0x00ba95e0
void BSShaderProperty::CheckCreateRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pRenderPassList, count == -1 ? 5 : count);
}

// @fnv 0x00ba9660
void BSShaderProperty::CheckCreateDepthMapRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pDepthMapRenderPassList, count);
}

// @fnv 0x00ba96d0
void BSShaderProperty::CheckCreateLocalMapRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pLocalMapRenderPassList, count);
}

// @fnv 0x00ba9740
void BSShaderProperty::CheckCreateConstAlphaRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pConstAlphaRenderPassList, count);
}

// @fnv 0x00ba97b0
void BSShaderProperty::CheckCreateWaterFogRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pWaterFogRenderPassList, count);
}

// @fnv 0x00ba9820
void BSShaderProperty::CheckSilhouetteRenderPassArray(int count)
{
    FnvRenderLists::Ensure(pSilhouettePassList, count);
}
