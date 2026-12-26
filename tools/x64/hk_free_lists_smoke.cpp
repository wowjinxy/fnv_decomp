#include <cassert>
#include <cstring>
#include <intrin.h>
#include "hkFreeListAllocator.h"
#include <fnv_win32_hk_freelist.inl>
#include "methods.inl"

// Observe just the server slots used by a list. No allocator substitutes
// are compiled into the game or used as evidence of server initialization.
struct BlockServer {
    using Block = hkFreeList::Block;
    alignas(128) char chunks[2][4096];
    int allocations = 0, releases = 0;
    Block* order[2]{};
    virtual void unused() { assert(false); }
    virtual void* allocate(int n) {
        assert(n == 4096 && allocations < 2);
        return chunks[allocations++];
    }
    virtual void release(Block* p) {
        assert(releases < 2);
        order[releases++] = p;
    }
    virtual hkBool valid(Block* p) { return p == reinterpret_cast<Block*>(chunks[0]); }
    virtual int size(const void*, int n) { assert(n == 4096); return n; }
};

int main() {
    struct Guarded {
        unsigned serverCounter;
        FnvHkFreeLists pools;
        unsigned softLimit;
    } owner;
    std::memset(&owner, 0xcd, sizeof(owner));
    auto& pools = owner.pools;
    pools.reset();
    assert(!pools.count);
    for (auto& slot : pools.storage) {
        assert(reinterpret_cast<unsigned>(slot.m_lastIncrementalBlock) == 0xcdcdcdcdu);
        assert(!slot.m_free && !slot.m_elementSize && !slot.m_memoryServer && !slot.m_numFreeElements);
    }
    BlockServer server;
    auto* device = reinterpret_cast<hkFreeListAllocatorServer*>(&server);
    pools.populate(device);
    assert(owner.serverCounter == 0xcdcdcdcdu && owner.softLimit == 0xcdcdcdcdu);
    assert(pools.count == 20 && pools.cursor == pools.storage + 20 && pools.end == pools.storage + 41);
    const int registration[41] = {2,19,18,17,16,15,15,14,14,13,13,12,12,11,11,1,1,10,10,9,9,
                                  8,8,7,7,6,6,5,5,4,4,0,0,3,3,3,3,3,3,3,3};
    for (int i = 0; i <= 40; ++i) {
        auto* p = pools.table[i];
        assert(p == pools.storage + registration[i] && p == pools.lists[registration[i]]);
        assert(p->m_memoryServer == device && !p->m_lastIncrementalBlock);
        unsigned bytes = i == 0 ? 4 : i < 4 ? i * 16 : i > 32 ? 640 : ((i + 1) / 2) * 32;
        assert(p->m_elementSize == bytes);
    }
    assert(pools.table[31]->m_blockSize == 65536 && pools.table[31]->m_align == 128);
    assert(pools.table[15]->m_blockSize == 32768 && pools.table[15]->m_align == 32);
    assert(pools.table[33]->m_blockSize == 20480 && pools.table[33]->m_maxBlockSize == 4208);
    auto* p = pools.table[1];
    void* first = p->AllocateElement();
    assert(first == server.chunks[0] + 16 && p->m_numFreeElements == 254);
    p->m_free = static_cast<hkFreeList::Element*>(first);
    p->m_free->m_next = nullptr;
    bool ok;
    assert(p->ValidateFreeList(&ok) == &ok && ok);
    p->m_free = reinterpret_cast<hkFreeList::Element*>(static_cast<char*>(first) + 1);
    assert(!*p->ValidateFreeList(&ok));
    p->ResetFreeList();
    assert(!p->m_free && !p->m_blocks && p->m_numFreeElements == 255);
    assert(p->AllocateElement() == first && server.allocations == 1);
    FreeListStatistics s{};
    p->calculateStatistics(&s);
    assert(s.m_iTotal == 4096 && s.m_iSpan == 16 && s.m_iStart == 254 * 16);
    auto* active = p->m_blocks;
    p->AllocateElement();
    auto* spare = p->m_blocks;
    p->m_blocks = active;
    spare->m_next = nullptr;
    p->m_freeBlocks = spare;
    hkFreeList::Block* blocks[2];
    p->CollectFreeNodes(blocks, 2);
    assert(blocks[0] == active && blocks[1] == spare);
    pools.release(p);
    assert(server.releases == 2 && server.order[0] == active && server.order[1] == spare);
    assert(!p->m_numFreeElements && !p->m_totalNumElements && pools.cursor == p);
    pools.release(pools.table[0]);
    assert(pools.cursor == p && server.releases == 2);
}
