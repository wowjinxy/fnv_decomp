// PC NiScreenGeometryData pool: screen elements are cookie-prefixed
// arrays, but the list of available pointers is an NiMalloc allocation.
#include "fnv_win32_screen_pool.h"
#include "fnv_native_allocator.h"

ScreenElementPool* g_screenElementPool;

// A902E0, both scalar and vector deleting destructor paths.
Element91950::~Element91950()
{
    FnvMemory::Free(points);
    FnvMemory::Free(colors);
    FnvMemory::Free(textures);
}

void Element91950::operator delete(void* p) noexcept { FnvMemory::Free(p); }
void Element91950::operator delete[](void* p) noexcept { FnvMemory::Free(p); }

// E7FC80/E7F900: destroy arrays newest first, then release the blocks on
// the return path. An empty array's cookie still owns the allocation.
static void ReleaseScreenBlocks(ScreenElementBlock* block)
{
    if (!block)
        return;
    if (block->elements) {
        auto* cookie = reinterpret_cast<unsigned*>(block->elements) - 1;
        if (*cookie)
            delete[] block->elements;
        else
            FnvMemory::Free(cookie);
    }
    ReleaseScreenBlocks(block->next);
    FnvMemory::Free(block);
}

// A90AC0
void ScreenElementPool::ReleaseResources()
{
    available.size = 0;
    ReleaseScreenBlocks(blocks);
    _NiFree_00aa10f0(available.items);
}

// A91930. PC does not clear 011F5E50 on shutdown.
void __cdecl DestroyGlobalPool()
{
    auto* pool = g_screenElementPool;
    if (pool) {
        pool->ReleaseResources();
        FnvMemory::Free(pool);
    }
}

// A91950 removes the first element, moving the last into its slot.
Element91950* ScreenElementPool::Get()
{
    if (!available.size) {
        AppendItems(nextBatch);
        nextBatch *= 2;
    }
    auto* item = static_cast<Element91950*>(available.items[0]);
    available.items[0] = available.items[--available.size];
    return item;
}
