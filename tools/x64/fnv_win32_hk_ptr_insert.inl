#include "fnv_win32_hk_ptr_lookup.h"
#include "hkMemoryAllocator.h"

// @fnv 0x00cb1ac0
void FUN_00cb18f0_t::rehash(hkMemoryAllocator& heap, int slots) {
    if (slots < 8) slots = 8;
    const bool borrowed = (m_iValueAfterStandIn & 0x80000000u) != 0;
    auto* old = reinterpret_cast<int*>(m_uiStandInValue);
    const int oldCount = m_iPairCount + 1;
    auto* words = static_cast<int*>(heap.blockAlloc(slots * 8));
    m_uiStandInValue = reinterpret_cast<int>(words);
    for (int i = 0; i < slots; ++i)
        words[i * 2] = -1;
    m_iPairCount = slots - 1;
    m_iValueAfterStandIn = 0;
    for (int i = 0; i < oldCount; ++i) {
        if (old[i * 2] != -1)
            insert(heap, old[i * 2], old[i * 2 + 1]);
    }
    if (!borrowed) heap.blockFree(old, oldCount * 8);
}

// @fnv 0x00cb1870
int FUN_00cb18f0_t::insert(hkMemoryAllocator& heap, int key, int value) {
    if (static_cast<int>(static_cast<unsigned>(m_iValueAfterStandIn) * 2) > m_iPairCount)
        rehash(heap, 2 * (m_iPairCount + 1));
    auto* words = reinterpret_cast<int*>(m_uiStandInValue);
    unsigned i = ((static_cast<unsigned>(key) >> 4) * 0x9e3779b1u) & m_iPairCount;
    while (words[i * 2] != -1 && words[i * 2] != key)
        i = (i + 1) & m_iPairCount;
    const int fresh = words[i * 2] == -1;
    m_iValueAfterStandIn += fresh;
    words[i * 2] = key;
    words[i * 2 + 1] = value;
    return fresh;
}

// CB1A90 calls CB1A60 even for borrowed storage. It does not reset
// the pointer after returning the owned block to the allocator.
void FUN_00cb18f0_t::release(hkMemoryAllocator& heap) {
    auto* words = reinterpret_cast<int*>(m_uiStandInValue);
    for (int i = 0; i <= m_iPairCount; ++i)
        words[2 * i] = -1;
    m_iValueAfterStandIn &= 0x80000000u;
    if (!m_iValueAfterStandIn)
        heap.blockFree(words, (m_iPairCount + 1) * 8);
}
