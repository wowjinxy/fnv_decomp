#pragma once
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include <cstring>

namespace FnvHavok {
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
