#include <cassert>
#include <cstddef>
#include <new>
#include <cstring>
#include <intrin.h>
#include <initializer_list>
#include "hkFreeListAllocator.h"
#include <fnv_win32_hk_freelist.inl>
#include "methods.inl"
#include "large.inl"

using Large = hkLargeBlockAllocator;

struct Pages : MemoryProvider {
    alignas(16) char page[8192];
    unsigned allocations = 0, releases = 0;

    void v00() override { assert(false); }
    hkBool canExtend() override { return false; }
    unsigned v08(unsigned n) override { assert(n <= sizeof page); return sizeof page; }
    Large::Page* v0c(unsigned n, unsigned* actual) override {
        assert(allocations == releases && n == sizeof page);
        ++allocations;
        *actual = n;
        return ::new (page) Large::Page{};
    }
    virtual void release(void* addr, unsigned bytes) {
        assert(addr == page && bytes == sizeof page && releases < allocations);
        ++releases;
    }
};

__declspec(noinline) void exercise(hkFreeListAllocatorServer& server, Large& heap) {
    const unsigned capacity = 8192 - 32 - 16;
    auto* a = static_cast<char*>(server.alloc_00dd84c0(1));
    assert(heap.footprint == 256 && heap.used == 240);
    bool ok = false;
    assert(*server.IsChunkInPageList(&ok, a) && !*server.IsChunkInPageList(&ok, a + 1));
    assert(server.getAllocatedSize(a, 1) == 240 && server.getAllocatedSizeWithOverhead(a, 1) == 256);
    assert(!heap.Allocate(capacity - 512)); // exactly 0x100 left
    auto* b = heap.Allocate(capacity - 528);
    assert(b && heap.m_uiChunkSize == 272);
    server.Free(b);
    server.Free(a);
    server.Free(nullptr);
    assert(heap.findLargestBlockSize() == capacity && !heap.used && !heap.footprint);

    a = static_cast<char*>(heap.Allocate(768));
    auto* gap = heap.Allocate(256);
    b = heap.Allocate(768);
    auto* last = heap.Allocate(256);
    server.Free(a);
    server.Free(b);
    assert(heap.treemap && !*server.IsChunkInPageList(&ok, a));
    assert(heap.Allocate(512) == a); // equal-sized sibling replaces the root
    assert(heap.Allocate(256) == a + 512);
    assert(heap.Allocate(528) == b); // remainder below 256 stays in the allocation
    assert(server.getAllocatedSizeWithOverhead(b, 528) == 768 && !heap.treemap);
    server.Free(a);
    server.Free(b);
    server.Free(a + 512);
    server.Free(gap);
    assert(heap.treemap);
    server.Free(last);
    assert(!heap.treemap && !heap.used && !heap.footprint && heap.m_uiChunkSize == capacity);

    auto* tmp = static_cast<int*>(server.criticalAlloc(32));
    assert(tmp && tmp[-4] == 1);
    server.criticalFree(tmp, 32);
    assert(!heap.used && !heap.footprint);
}

struct TwoPages final : Pages {
    alignas(16) char extra[8192];
    Large::Page* v0c(unsigned n, unsigned* actual) override {
        assert(n == sizeof page && allocations < 2);
        *actual = n;
        return ::new (allocations++ ? extra : page) Large::Page{};
    }
    void release(void* addr, unsigned bytes) override {
        assert(bytes == sizeof page && addr == (releases ? extra : page));
        ++releases;
    }
};

static void walkPages() {
    TwoPages provider;
    Large heap(&provider);
    auto iter = heap.getIterator();
    assert(!iter.current && !heap.AdvanceState(iter));
    HkFLA_Stats stats{};
    stats.f08 = 0x12345678;
    heap.calculateStatistics(&stats);
    assert(!stats.unk00 && !stats.f04 && !stats.f14);
    void* first = heap.alloc_00dd84c0(6000);
    void* second = heap.alloc_00dd84c0(7000);
    assert(first && second && provider.allocations == 2);
    heap.calculateStatistics(&stats);
    assert(stats.unk00 == 16384 && stats.f04 == 13008 && stats.f08 == 0x12345678);
    assert(stats.f0c == 16384 - 13008 && !stats.f10 && stats.f14 == 8144 - 6016);
    iter = heap.getIterator();
    for (void* payload : {first, second}) {
        assert(iter.current + 1 == payload && (iter.current->head & 2));
        assert(heap.AdvanceState(iter) && !(iter.current->head & 2));
        assert(bool(heap.AdvanceState(iter)) == (payload == first));
    }
    assert(!iter.current && !heap.AdvanceState(iter));
    heap.Free(first);
    heap.PurgeAndSelectBlock();
    assert(heap.pageBytes() == 8192 && provider.releases == 1);
    iter = heap.getIterator();
    assert(iter.current + 1 == second);
    heap.Free(second);
    heap.PurgeAndSelectBlock();
    assert(!heap.pageBytes() && provider.releases == 2);
}

int main() {
    walkPages();
    for (unsigned i = 0; i < 32; ++i) {
        assert(hkLargeBlockAllocator__bitToIndex(1u << i) == i);
        unsigned first = (2u + (i & 1)) << ((i >> 1) + 7);
        assert(fnv_00dd7e00::hkLargeBlockAllocator__computeTreeIndex(first) == i);
    }
    Pages provider;
    {
        Large heap(&provider);
        assert(!heap.Allocate(256));
        exercise(heap, heap);
        heap.ProcessAllItems();
        assert(provider.releases == 1);
        FnvHkFreeLists pools;
        pools.reset();
        pools.populate(&heap);
        auto* list = pools.table[1];
        auto* item = list->AllocateElement();
        assert(item && heap.used == 4096 && heap.footprint == 4112);
        assert(list->m_numFreeElements == 254);
        bool valid = false;
        assert(*list->ValidateFreeList(&valid));
        pools.release(list);
        assert(!heap.used && !heap.footprint && !heap.treemap);
        assert(provider.allocations == 2 && provider.releases == 1);
        exercise(heap, heap);
        assert(provider.allocations == 2); // reuse the page retained after list release
    }
    assert(provider.releases == 2);
    alignas(Large) unsigned char buffer[sizeof(Large)];
    hkFreeListAllocatorServer* server = ::new (buffer) Large(&provider);
    assert(server->alloc_00dd84c0(400));
    assert(server->destroyServer(1) == server && provider.releases == 3);
}
