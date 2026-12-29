// Include once, before the tile unit's other Gamebryo headers.
#include "fnv_win32_menu_registry.h"
#include "fnv_native_allocator.h"
#include "NiTMallocInterface.h"
#define FNV64_NITARRAY_INLINE_BODIES
#include "NiTPrimitiveArray.h"
#undef FNV64_NITARRAY_INLINE_BODIES

// 0096AFC0 and 004EDE70: storage for pointers, no ownership of their targets.
template<> Tile** NiTMallocInterface<Tile*>::Allocate(unsigned count)
{
    return static_cast<Tile**>(_NiMalloc_00aa1070(count * sizeof(Tile*)));
}

template<> void NiTMallocInterface<Tile*>::Deallocate(Tile** slots)
{
    _NiFree_00aa10f0(slots);
}

namespace FnvMenuRoots {
    using Table = NiTPrimitiveArray<Tile*>;
    static_assert(sizeof(Table) == 0x10 && offsetof(Table, m_pBase) == 4);
    static_assert(offsetof(Table, m_usMaxSize) == 8 && offsetof(Table, m_usSize) == 10);
    static_assert(offsetof(Table, m_usESize) == 12 && offsetof(Table, m_usGrowBy) == 14);
    static Table roots; // 011F3508: 00FB3E60 constructs (0, 1); 00FDA800 releases storage.
    constexpr unsigned first = 1001;
    constexpr unsigned count = 1084 - first + 1;

    void Reserve()
    {
        // 0071E400 only requests SetSize(84), including a second call after construction.
        if (roots.GetAllocatedSize() == count)
            return;
        auto* old = roots.GetBase();
        roots.m_usMaxSize = count;
        roots.m_pBase = NiTMallocInterface<Tile*>::Allocate(count);
        for (unsigned i = 0; i < count; ++i)
            roots.GetAt(i) = i < roots.GetSize() ? old[i] : nullptr;
        NiTMallocInterface<Tile*>::Deallocate(old);
    }

    void Set(int id, Tile* tile)
    {
        const unsigned slot = static_cast<unsigned>(id) - first;
        if (slot < roots.GetAllocatedSize())
            roots.SetAt(slot, tile);
    }
}

// @fnv 0x00a09030
Tile* __cdecl Tile_GetMenuByClass(int id)
{
    using namespace FnvMenuRoots;
    const unsigned slot = static_cast<unsigned>(id) - first;
    return slot < count && slot < roots.GetSize() ? roots.GetAt(slot) : nullptr;
}
