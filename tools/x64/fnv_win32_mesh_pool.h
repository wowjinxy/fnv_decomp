#pragma once
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include <cstring>

namespace FnvHavok {
// Reset leaves the pointer buffer in place. Only the second step of
// destruction releases it; the high bit marks borrowed storage.
template<unsigned Stride>
struct MeshList {
    void** blocks;
    int count;
    unsigned capacity;
    void* first;
    int items;

    void reset()
    {
        for (int i = 0; i < count; ++i) {
            void* block = blocks[i];
            hkMemoryRouter::getInstancePtr()->heap().blockFree(block, 32 * Stride + 8);
        }
        count = 0;
        first = nullptr;
        items = 0;
    }

    void destroy()
    {
        reset();
        auto& heap = hkMemoryRouter::getInstancePtr()->heap();
        if (!(capacity & 0x80000000u))
            heap.bufFree(blocks, (capacity & 0x3fffffffu) * sizeof(void*));
        capacity = 0x80000000u;
        blocks = nullptr;
    }
};
static_assert(sizeof(MeshList<0x50>) == 20 && offsetof(MeshList<0x50>, items) == 16);

// Four PC mesh pools differ only in the size of each of 32 slots.
// Only the first pointer in an unused slot belongs to the free list.
template<unsigned Stride, class Block, class Flags>
Block* allocateMeshPool(void* header, Block**& data, int& count, const Flags& flags)
{
    static_assert(sizeof(Block*) == 4 && sizeof(Flags) == 4);
    constexpr unsigned tail = 32 * Stride;
    auto& heap = hkMemoryRouter::getInstancePtr()->heap();
    auto* bytes = static_cast<unsigned char*>(heap.blockAlloc(tail + 8));
    unsigned char* next = nullptr;
    for (int i = 31; i >= 0; --i) {
        auto* slot = bytes + i * Stride;
        std::memcpy(slot, &next, sizeof(next));
        next = slot;
    }
    const int used = 0;
    std::memcpy(bytes + tail, &next, sizeof(next));
    std::memcpy(bytes + tail + 4, &used, sizeof(used));

    auto* router = hkMemoryRouter::getInstancePtr();
    if (count == static_cast<int>(flags & 0x3fffffff))
        hkArrayUtil::_reserveMore(router->heap(), header, sizeof(Block*));
    // Growth may have changed the pointer list. Keep the new pool first.
    auto* block = reinterpret_cast<Block*>(bytes);
    data[count++] = block;
    if (count > 1) {
        data[count - 1] = data[0];
        data[0] = block;
    }
    return block;
}
}
