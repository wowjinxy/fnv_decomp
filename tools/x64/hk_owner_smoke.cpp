#include <cassert>
#include <cstdio>
#include <cstring>
#include <intrin.h>
#include <new>
#include "hkFreeListAllocator.h"
#include <fnv_win32_hk_frame.h>
#include "hkMemoryRouter.h"
#include "fnv_win32_hk_memory_state.h"
#include "fnv_win32_hk_text.h"
#include "large.inl"

#include "fnv_native_havok_memory.h"

struct TestBacking final : bhkMemoryAllocator {
    alignas(128) char page[131072];
    unsigned allocs = 0, frees = 0;
    bool fail = false;
    void* blockAlloc(int n) override {
        if (fail) return nullptr;
        assert(allocs == frees && n == sizeof page);
        ++allocs;
        return ::new (page) hkLargeBlockAllocator::Page{};
    }
    void blockFree(void* p, int size) override {
        assert(p == page && size == sizeof page && frees < allocs);
        ++frees;
    }
};

static void limits() {
    static TestBacking backing;
    hkSystemMemoryBlockServer pages(&backing, 4096);
    unsigned actual = 37;
    assert(!pages.canExtend() && !pages.resize(nullptr, 0, 4096, &actual) && actual == 37);
    assert(pages.GetBlockSize(4095) == 4096 && pages.GetBlockSize(4096) == 32768);
    assert(pages.GetBlockSize(32769) == 65536 && pages.remaining() == -1);
    assert(pages.setMemoryLimit(sizeof backing.page));
    assert(pages.GetBlockSize(1) == sizeof backing.page);
    assert(!pages.allocate(131073, &actual) && actual == 37 && !pages.used);
    void* p = pages.allocate(131072, &actual);
    assert(p && actual == 131072 && !pages.remaining() && !pages.setMemoryLimit(1));
    assert(pages.getMemoryLimit() == 131072 && pages.GetBlockSize(33) == 33);
    pages.release(p, actual);
    assert(pages.setMemoryLimit(1));
    p = pages.criticalAlloc(131072);
    assert(p && !pages.used);
    pages.criticalFree(p, 131072);
    assert(backing.allocs == 2 && backing.frees == 2);
    backing.fail = true;
    assert(pages.setMemoryLimit(0) && !pages.allocate(16, &actual));
    assert(actual == 16 && pages.used == 16);
}

__declspec(noinline) void check(hkMemoryAllocator& base, hkFreeListAllocator& owner) {
    assert(owner.pools.count == 20 && owner.m_iCur == 0);
    assert(!base.getAllocatedSize(nullptr, 0));
    assert(base.getAllocatedSize(nullptr, 1) == 16);
    assert(base.getAllocatedSize(nullptr, 640) == 640);
    assert(owner.GetUnkA94_00d5fba0() == 0x7fffffff);
    assert(!hkOutOfMemoryState);
    owner.setMemorySoftLimit(32);
    assert(base.canAllocSingleBlock(31) && !base.canAllocTotal(32));
    void* p = base.blockAlloc(1);
    assert(p && base.getAllocatedSize(p, 1) == 16);
    assert(hkOutOfMemoryState == 1); // 16 bytes plus 16 bytes of list metadata
    hkSetOutOfMemoryState(0);
    owner.setMemorySoftLimit(0x7fffffff);
    int request = 641;
    void* large = base.bufAlloc(request);
    assert(large && request == 641 && base.getAllocatedSize(large, 641) == 656);
    hkMemoryAllocator::MemoryStatistics stats;
    base.getMemoryStatistics(stats);
    assert(stats.m_allocated == 131072 && stats.m_inUse == 16 + 656);
    assert(stats.m_totalAvailable == 0xffffffffu && !hkOutOfMemoryState);
    base.bufFree(large, request);
    base.resetPeakMemoryStatistics();
    assert(owner.m_maxFree == 16);
    base.blockFree(p, 1);
    void* group[3];
    base.blockAllocBatch(group, 3, 1);
    assert(group[0] == p && group[1] && group[2]);
    void* saved = group[1];
    group[1] = nullptr;
    base.blockFreeBatch(group, 3, 1);
    assert(owner.pools.table[1]->m_numFreeElements == 254);
    base.blockFree(saved, 1);
    bool ok = false;
    assert(*owner.isOk_00d5f890(&ok));
    base.blockAllocBatch(group, 3, 1024);
    assert(group[0] && group[1] && group[2] && group[0] != group[1]);
    base.blockFreeBatch(group, 3, 1024);
    owner.AllocateBlocks(1);
}

int main() {
    limits();
    static TestBacking backing;
    hkSystemMemoryBlockServer pages(&backing);
    static hkMemoryRouter router;
    alignas(128) static char scratch[32768];
    router.m_stack.m_next = scratch;
    hkMemoryRouter::replaceInstance(&router);
    struct Embedded {
        unsigned before;
        alignas(hkFreeListAllocator) char bytes[0xa9c];
        unsigned after;
    } slot;
    std::memset(&slot, 0xcd, sizeof slot);
    auto* alloc = ::new (slot.bytes) hkFreeListAllocator(&pages);
    FnvHkFreeListFrame frame;
    assert(frame.info.m_stackSize == 0x32000 && frame.info.m_solverBufferSize == 0x600000);
    assert(!hkPublishedFreeList);
    frame.publish(*alloc);
    assert(frame.allocator == alloc && hkPublishedFreeList == alloc && pages.owner == &backing);
    check(*alloc, *alloc);
    assert(router.m_stack.m_next.val() == scratch);
    hkPublishedFreeList = nullptr;
    alloc->~hkFreeListAllocator();
    assert(backing.allocs == 1 && backing.frees == 1 && !pages.used);
    assert(slot.before == 0xcdcdcdcd && slot.after == 0xcdcdcdcd);
    hkMemoryRouter::replaceInstance(nullptr);
}
