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

// @fnv 0x00cb1fe0
void FUN_00cb18f0_t::reservePairs(hkMemoryAllocator& heap, int count) {
    const int needed = static_cast<int>(2u * count);
    int slots = 8;
    while (slots < needed)
        slots = static_cast<int>(2u * slots);
    rehash(heap, slots);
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

// @fnv 0x00cb19b0
void FUN_00cb18f0_t::RemoveEntry(int slot) {
    auto* words = reinterpret_cast<int*>(m_uiStandInValue);
    const unsigned mask = m_iPairCount;
    unsigned empty = slot;
    --m_iValueAfterStandIn;
    words[2 * empty] = -1;
    unsigned first = (empty - 1) & mask;
    while (words[2 * first] != -1)
        first = (first - 1) & mask;
    first = (first + 1) & mask;
    for (unsigned i = (empty + 1) & mask; words[2 * i] != -1; i = (i + 1) & mask) {
        unsigned hash = ((static_cast<unsigned>(words[2 * i]) >> 4) * 0x9e3779b1u) & mask;
        if ((i >= first && hash > empty) || (i < empty && (hash > empty || hash <= i)) ||
            (hash > empty && hash < first))
            continue;
        words[2 * empty] = words[2 * i];
        words[2 * empty + 1] = words[2 * i + 1];
        words[2 * i] = -1;
        empty = i;
    }
}

// @fnv 0x00cb1a60
void FUN_00cb18f0_t::clear() {
    auto* words = reinterpret_cast<int*>(m_uiStandInValue);
    for (int i = 0; i <= m_iPairCount; ++i)
        words[2 * i] = -1;
    m_iValueAfterStandIn &= 0x80000000u;
}

// CB1A90 leaves the pointer untouched after returning owned storage.
// @fnv 0x00cb1a90
void FUN_00cb18f0_t::release(hkMemoryAllocator& heap) {
    clear();
    if (!m_iValueAfterStandIn)
        heap.blockFree(reinterpret_cast<void*>(m_uiStandInValue), (m_iPairCount + 1) * 8);
}
