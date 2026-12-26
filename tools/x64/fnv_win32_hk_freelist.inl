#include "fnv_win32_hk_freelist.h"

// DD7110 leaves the incremental cursor untouched. DD74B0 clears it
// when the slot becomes an actual size class.
// @fnv 0x00dd7110
void hkFreeList::resetSlot() {
    m_free = nullptr;
    m_blocks = m_freeBlocks = nullptr;
    m_blockSize = m_align = 0;
    m_top = m_blockEnd = nullptr;
    m_numFreeElements = m_totalNumElements = 0;
    m_memoryServer = nullptr;
    m_elementSize = m_maxBlockSize = 0;
}

// @fnv 0x00dd7650
hkFreeList* hkFreeList::configure(int size, int alignment, int bytes, hkFreeListAllocatorServer* server) {
    _init(size, alignment, bytes, reinterpret_cast<int>(server));
    return this;
}

// @fnv 0x00d5fc70
void FnvHkFreeLists::release(hkFreeList* slot) {
    slot->freeAllMemory();
    if (slot + 1 == cursor) --cursor;
}

// @fnv 0x00d60020
hkFreeList* FnvHkFreeLists::add(int size, int alignment, int bytes, hkFreeListAllocatorServer* server) {
    if (cursor >= end) __debugbreak();
    auto* slot = cursor++;
    slot->configure(size, alignment, bytes, server);
    for (int i = 0; i < count; ++i) {
        if (lists[i]->m_elementSize == slot->m_elementSize) {
            release(slot);
            return lists[i];
        }
    }
    lists[count++] = slot;
    return slot;
}

// D60270 calls setMemorySoftLimit between these two steps.
void FnvHkFreeLists::reset() {
    count = 0;
    for (auto& slot : storage) slot.resetSlot();
}

void FnvHkFreeLists::populate(hkFreeListAllocatorServer* server) {
    cursor = storage;
    end = storage + 41;
    for (auto& slot : table) slot = nullptr;
    table[32] = add(512, 128, 65536, server);
    table[16] = add(256, 32, 32768, server);
    table[0] = add(0, 4, 256, server);
    auto* largest = add(544, 128, 20480, server);
    for (int i = 33; i <= 40; ++i) table[i] = largest;
    for (int i = 40; i > 0; --i) {
        if (table[i]) continue;
        int size = 16 * i;
        table[i] = add(size, size >= 64 ? 32 : 16, size < 256 ? 4096 : size * 16, server);
    }
}
