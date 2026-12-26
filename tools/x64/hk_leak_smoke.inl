#include <cassert>
#include "fnv_native_havok_memory.h"

void testLeakTracking() {
    using namespace FnvHkTrace;
    struct Heap final : bhkMemoryAllocator {
        int live = 0, queries = 0, frees = 0;
        void* freed[32]{};
        int bytes[32]{};
        void* blockAlloc(int n) override {
            ++live;
            return bhkMemoryAllocator::blockAlloc(n);
        }
        void blockFree(void* p, int n) override {
            if (!p) { assert(n == 0); return; }
            assert(live > 0 && frees < 32);
            freed[frees] = p;
            bytes[frees++] = n;
            --live;
            bhkMemoryAllocator::blockFree(p, n);
        }
        int getAllocatedSize(const void* p, int n) override {
            assert(p);
            ++queries;
            return n + 7;
        }
    } debug, child, monitor;
    Pair slots[8]{};
    AllocationMap map{slots, 0x80000000u, 7};
    map.release(debug);
    for (unsigned i = 0; i < 4; ++i)
        assert(map.insert(debug, 0x70 + 128*i, {int(i), 21, 1}));
    assert(map.find(0x70) == 7 && map.find(0xf0) == 0);
    map.remove(7);
    assert(map.find(0xf0) == 7 && map.find(0x70) == 8 && map.count() == 3);
    assert(!map.insert(debug, 0xf0, {42, 5, 0}));
    assert(map.insert(debug, 0x270, {7, 4, 1}));
    assert(map.insert(debug, 0x2f0, {8, 9, 0}));
    assert(!debug.frees && debug.live == 1 && map.mask == 15 && map.count() == 5);
    auto recorded = map.pairs[map.find(0xf0)].value;
    assert(recorded.trace == 42 && recorded.size == 5 && !recorded.buffer);
    map.grow(debug, 32);
    assert(debug.frees == 1 && debug.bytes[0] == 256);
    map.release(debug);
    assert(!debug.live && debug.bytes[1] == 512);

    auto* previous = hkMemoryRouter::getInstancePtr();
    hkMemoryRouter router;
    router.setDebug(&debug);
    router.setHeap(&monitor);
    hkMemoryRouter::replaceInstance(&router);
    {
        unsigned char result[3] = {0x23, 0xff, 0x42};
        unsigned high = 0xf0000000u, low = 0x20;
        assert(LessThan(result + 1, &high, &low) == result + 1 && !result[1]);
        assert(CompareLessThan(result + 1, low, high) == result + 1 && result[1] == 1);
        assert(result[0] == 0x23 && result[2] == 0x42);
        unsigned* pointers[]{&high, &low, &high, &low, &high};
        FnvHkSort::sort<FnvHkSort::Address>(pointers, 5);
        for (int i = 1; i < 5; ++i)
            assert(reinterpret_cast<unsigned>(pointers[i-1]) <= reinterpret_cast<unsigned>(pointers[i]));
        auto make = [&](int count) {
            return hkDebugMemorySnapshot{
                static_cast<unsigned*>(debug.blockAlloc(count * 4)),
                static_cast<SnapshotAllocationInfo*>(debug.blockAlloc(count * 72)), count};
        };
        auto a = make(5), b = make(2);
        unsigned input[] = {high, 7, low, 7, 0x80000001u};
        for (int i = 0; i < 5; ++i) {
            a.m_pointers[i] = input[i];
            a.m_info[i] = {i + 10, {input[i]}, 1};
        }
        b.m_pointers[0] = high;
        b.m_pointers[1] = 7;
        b.m_info[0] = b.m_info[1] = {};
        a.subtract_00dd7090(b);
        unsigned expected[] = {0, 7, low, 0x80000001u, 0};
        assert(a.m_numPointers == 5 && !std::memcmp(a.m_pointers, expected, sizeof(expected)));
        assert(b.m_pointers[0] == 7 && b.m_pointers[1] == high);
        for (int i = 0; i < 5; ++i) {
            auto& record = a.m_info[i];
            assert(record.depth == 1 && record.trace[0] == input[record.size - 10]);
            assert(record.trace[0] == (i == 0 ? 7 : i == 4 ? high : expected[i]));
        }
        a.FreeBuffers();
        b.FreeBuffers();
        assert(!debug.live);
    }
    int reports = 0;
    LeakDetector detector;
    detector.init(&child, &debug, [](const char*, void* p) { ++*static_cast<int*>(p); }, &reports);
    hkMemoryAllocator& api = detector;
    hkDebugMemorySnapshot snapshot{};
    assert(!detector.snapshot(&snapshot) && !snapshot.m_numPointers);
    api.blockFree(nullptr, 0);
    auto* block = api.blockAlloc(13);
    int n = 6;
    auto* buf = api.bufAlloc(n);
    std::memcpy(buf, "hello", n);
    assert(detector.used == 33 && detector.tree.count == 1 && child.live == 2);
    assert(detector.map->pairs[detector.map->find(reinterpret_cast<unsigned>(buf))].value.buffer);
    assert(!detector.map->pairs[detector.map->find(reinterpret_cast<unsigned>(block))].value.buffer);
    n = 18;
    auto* bigger = api.bufRealloc(buf, 6, n);
    assert(child.frees == 1 && child.freed[0] == buf && !std::memcmp(bigger, "hello", 6));
    n = 3;
    auto* smaller = api.bufRealloc(bigger, 18, n);
    assert(child.frees == 2 && child.freed[1] == bigger && !std::memcmp(smaller, "hel", 3));
    assert(!detector.snapshot(&snapshot) && snapshot.m_numPointers == 2 && monitor.queries == 2);
    assert(snapshot.m_pointers[0] != snapshot.m_pointers[1]);
    for (int i = 0; i < 2; ++i) {
        auto* item = reinterpret_cast<void*>(snapshot.m_pointers[i]);
        assert(item == block || item == smaller);
        assert(snapshot.m_info[i].size == (item == block ? 13 : 3));
        assert(!snapshot.m_info[i].depth && !snapshot.m_info[i].trace[15]);
    }
    api.bufFree(smaller, 3);
    api.blockFree(block, 13);
    assert(!child.live && !detector.used && !detector.map->count());
    int mark = debug.frees;
    assert(!detector.snapshot(&snapshot) && !snapshot.m_pointers && !snapshot.m_info && !snapshot.m_numPointers);
    assert(debug.frees == mark + 2 && debug.bytes[mark] == 8 && debug.bytes[mark + 1] == 144);
    auto* nodes = detector.tree.nodes;
    auto* pairs = detector.map->pairs;
    auto* table = detector.map;
    mark = debug.frees;
    detector.quit();
    assert(debug.frees == mark + 3 && debug.freed[mark] == nodes && debug.freed[mark + 1] == pairs &&
           debug.freed[mark + 2] == table && debug.bytes[mark + 2] == 12);
    assert(!debug.live && !monitor.live && !reports);
    hkMemoryRouter::replaceInstance(previous);
}
