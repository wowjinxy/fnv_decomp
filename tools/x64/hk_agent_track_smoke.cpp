#include <cassert>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <fnv_win32_hk_byte_array.inl>
#include <fnv_win32_hk_agent_track.h>
#include <hkpAgentNnEntry.h>
#include <hkpCollisionDispatcher.h>
#include <hkpLinkedCollidable.h>
#include <hkpAgentNnTrack.h>
#include <hkpConstraintOwner.h>
#include <machine.inl>
#include <fnv_win32_hk_agent_split.inl>
#include <fnv_win32_hk_split_storage.inl>
#include <FinishingFlag.h>
#include <hkpAgent1nSector.h>
#include <child_heap.inl>

using Key = hkpLinkedCollidable::CollisionKeyEntry;
struct Heap : bhkMemoryAllocator {
    int sectors = 0;
    void* blockAlloc(int bytes) override {
        if (bytes == 512) ++sectors;
        return bhkMemoryAllocator::blockAlloc(bytes);
    }
    void blockFree(void* p, int bytes) override {
        if (bytes == 512) --sectors;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

template<class T> struct Fixture {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* ptr() { return reinterpret_cast<T*>(bytes); }
};
static Fixture<hkpCollisionDispatcher> dispatcher;
static Fixture<hkpConstraintOwner> owner;
static Fixture<hkpLinkedCollidable> sides[2];
static unsigned seen;
static void __cdecl destroyed(FourByteState* record, hkpAgentData* payload, hkpContactMgr* mgr,
                              hkpConstraintOwner& constraintOwner, hkpCollisionDispatcher* disp)
{
    auto* bytes = reinterpret_cast<unsigned char*>(record);
    assert(&constraintOwner == owner.ptr() && disp == dispatcher.ptr());
    assert(reinterpret_cast<unsigned char*>(payload) == bytes + (bytes[0] == 4 ? 48 : 32));
    const unsigned id = bytes[127];
    assert(id < 8 && !(seen & (1u << id)));
    assert(mgr == reinterpret_cast<hkpContactMgr*>(id + 1));
    seen |= 1u << id;
}

static Key* keys(int i) {
    return reinterpret_cast<Key*>(sides[i].ptr()->m_collisionEntries.m_data);
}
static hkpAgentNnEntry* append(hkpAgentNnTrack& track, int id)
{
    auto* slot = hkAgentNnMachine_AllocateEntry(&track);
    std::memset(slot, id, 128);
    auto* entry = reinterpret_cast<hkpAgentNnEntry*>(slot);
    entry->m_ucAgentType = id % 2 ? 4 : 2;
    entry->m_ucNnTrackType = 3;
    entry->m_contactMgr = reinterpret_cast<hkpContactMgr*>(id + 1);
    for (int i = 0; i < 2; ++i) {
        int side = i ^ (id & 1);
        auto* col = sides[side].ptr();
        entry->m_collidable[i] = col;
        int index = col->m_collisionEntries.m_iElementCount++;
        entry->m_agentIndexOnCollidable[i] = static_cast<unsigned short>(index);
        keys(side)[index] = {reinterpret_cast<NarrowPhaseAgentEntry*>(entry), sides[1-side].ptr()};
    }
    return entry;
}

static void checkSplit(Heap& heap, bool sparse, int count, const char* stay, const char* move)
{
    Fixture<hkpSimulationIsland> islands[3];
    Fixture<hkpEntity> bodies[3];
    Key table[3][9]{};
    for (int i = 0; i < 3; ++i) {
        auto* island = islands[i].ptr();
        island->storageIndex = i ? i : 0xffff;
        island->bytesUsedInLastSector = 512;
        island->sectors = {&island->inlineSector, 0, 0x80000001u};
        auto* body = bodies[i].ptr();
        body->m_simulationIsland = island;
        auto& col = body->m_kCollidable;
        static_assert(offsetof(hkpEntity, m_kCollidable) == 16);
        col.m_ownerOffset = -16;
        col.m_collisionEntries.m_data = reinterpret_cast<char*>(table[i]);
        col.m_collisionEntries.m_iCapacityState = int(0x80000009u);
    }
    auto& src = *islands[1].ptr();
    if (count == 3)
        hkArrayUtil::_reserve(heap, &src.sectors, 2, sizeof(void*));
    for (int id = 0; id < count; ++id) {
        auto* entry = reinterpret_cast<hkpAgentNnEntry*>(hkAgentNnMachine_AllocateEntry(FnvAgent::trackOf(src)));
        std::memset(entry, id, 128);
        entry->m_iElementCount = 128;
        int dest = (id == 0 || id == 3 || id == 8) ? 2 : 1;
        for (int j = 0; j < 2; ++j) {
            int side = (id & 1) == j ? 0 : dest;
            auto* col = &bodies[side].ptr()->m_kCollidable;
            entry->m_collidable[j] = col;
            int index = col->m_collisionEntries.m_iElementCount++;
            entry->m_agentIndexOnCollidable[j] = static_cast<unsigned short>(index);
            table[side][index] = {reinterpret_cast<NarrowPhaseAgentEntry*>(entry),
                                  &bodies[dest-side].ptr()->m_kCollidable};
        }
    }
    auto* buffer = src.sectors.data;
    SplitIslandAgents(src, sparse);
    assert(islands[0].ptr()->sectors.count == 0);
    if (!sparse) assert((src.sectors.data == buffer) == (count <= 4));
    for (int i = 1; i <= 2; ++i) {
        auto& island = *islands[i].ptr();
        auto& list = island.sectors;
        const char* expected = i == 1 ? stay : move;
        unsigned n = unsigned(std::strlen(expected));
        assert(list.count == (n + 3) / 4);
        assert(island.bytesUsedInLastSector == (n % 4 ? n % 4 * 128 : 512));
        for (unsigned j = 0; j < n; ++j) {
            auto* p = reinterpret_cast<unsigned char*>(list.data[j / 4]) + j % 4 * 128;
            const int id = expected[j] - '0';
            assert(p[127] == id);
            auto* entry = reinterpret_cast<hkpAgentNnEntry*>(p);
            assert(table[0][id].m_pAgentEntry == reinterpret_cast<NarrowPhaseAgentEntry*>(entry));
            assert(table[i][entry->m_agentIndexOnCollidable[1-(id&1)]].m_pAgentEntry == table[0][id].m_pAgentEntry);
        }
        auto* track = FnvAgent::trackOf(island);
        while (list.count)
            _hkAgentNnMachine_InternalDeallocateEntry(track, FnvAgent::last(*track));
        if (!(list.capRaw & 0x80000000u))
            heap.bufFree(list.data, (list.capRaw & 0x3fffffffu) * sizeof(void*));
    }
    assert(heap.sectors == 0);
}

static void checkSplitStorage(Heap& heap)
{
    Fixture<hkpSimulationIsland> storage;
    auto& island = *storage.ptr();
    Fixture<hkpEntity> bodies[2];
    hkpEntity* entries[] = {bodies[0].ptr(), bodies[1].ptr()};
    auto& list = island.entities;
    list = {entries, 2, 0x80000002u};
    FnvAgent::prepareEntitySplit(list, nullptr, 1);
    assert(list.data == entries && !list.count && list.capRaw == 0x80000002u);
    list.count = 2;
    hkArrayNative<hkpEntity*> old{nullptr, 0, 0x80000000u};
    FnvAgent::prepareEntitySplit(list, &old, 1);
    assert(old.data == entries && old.count == 2 && old.capRaw == 0x80000002u);
    assert(list.data && list.data != entries && !list.count && list.capRaw >= 1 && list.capRaw < 0x40000000u);
    list.data[list.count++] = old.data[1];
    auto* owned = list.data;
    FnvAgent::prepareEntitySplit(list, &old, 2);
    assert(old.data == owned && old.count == 1 && old.data[0] == bodies[1].ptr());
    assert(list.data == entries && !list.count && list.capRaw == 0x80000002u);
    heap.bufFree(old.data, old.capRaw * sizeof(*old.data));

    hkpAgentNnSector* borrowed[16]{};
    auto& sectors = island.sectors;
    sectors = {borrowed, 0, 0x80000010u};
    FnvAgent::compactSplitSectors(island);
    assert(sectors.data == borrowed && sectors.capRaw == 0x80000010u);
    constexpr int counts[] = {0, 1, 4, 5, 12};
    for (int n : counts) {
        sectors = {nullptr, 0, 0x80000000u};
        hkArrayUtil::_reserve(heap, &sectors, 16, sizeof(*sectors.data));
        sectors.count = n;
        for (int i = 0; i < n; ++i)
            sectors.data[i] = reinterpret_cast<hkpAgentNnSector*>(&borrowed[i]);
        FnvAgent::compactSplitSectors(island);
        assert(sectors.count == n && sectors.capRaw == (n == 0 ? 4u : n <= 4 ? 8u : 16u));
        for (int i = 0; i < n; ++i)
            assert(sectors.data[i] == reinterpret_cast<hkpAgentNnSector*>(&borrowed[i]));
        heap.bufFree(sectors.data, sectors.capRaw * sizeof(*sectors.data));
    }
}

static void checkCacheFlip()
{
    struct alignas(16) Slot {
        FnvHkFeatureCache cache;
        unsigned guard;
    };
    static_assert(sizeof(Slot) == 16);
    for (unsigned char a = 1; a <= 3; ++a)
        for (unsigned char b = 1; a + b <= 4; ++b)
            for (int packed = 0; packed < 256; ++packed) {
                Slot slot = {{{1, 2, 3, 4}, a, b, static_cast<unsigned char>(packed), 0xfe}, 0xdeadbeef};
                const Slot before = slot;
                auto& cache = slot.cache;
                cache.flip();
                assert(cache.countA == b && cache.countB == a);
                assert(cache.packedDimensions == (packed % 16 * 16 + packed / 16));
                assert(cache.trailing == 0xfe && slot.guard == before.guard);
                const int last = a + b - 1;
                for (int i = 0; i < 4; ++i) {
                    const bool reverse = (i == 0 || i == last || (a == 2 && b == 2));
                    assert(cache.vertices[i] == before.cache.vertices[reverse ? last - i : i]);
                }
                cache.flip();
                assert(std::memcmp(&slot, &before, sizeof(slot)) == 0);
            }
}

static void checkMoves()
{
    alignas(8) unsigned char actual[80], expected[80];
    for (int src = 0; src <= 16; ++src)
        for (int dst = 0; dst <= 16; ++dst)
            for (unsigned n = 0; n <= 64; ++n) {
                for (unsigned i = 0; i < sizeof(actual); ++i)
                    actual[i] = expected[i] = static_cast<unsigned char>(i);
                std::memmove(expected + dst, expected + src, n);
                hkMemUtil_memMove(actual + dst, actual + src, n);
                assert(std::memcmp(actual, expected, sizeof(actual)) == 0);
            }
    const int states[] = {1, 2, -1, 257, 0};
    for (int state : states) {
        hkSetOutOfMemoryState(state);
        assert(hkSimulationOutOfMemory() == (state == 1));
    }
}

int main()
{
    checkMoves();
    checkCacheFlip();
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        struct Sectors : Q25<hkpAgent1nSector*> {
            explicit Sectors(hkpAgent1nSector** borrowed) : Q25(FinishingFlag{}) {
                m_data = borrowed;
                m_iElementCount = 1;
                q136 = DONT_DEALLOCATE_FLAG | 1;
            }
            hkpAgent1nSector** data() { return m_data; }
        };
        static_assert(sizeof(Sectors) == 12);
        auto sector = static_cast<hkpAgent1nSector*>(hkpAgent1nSector::operator new(512));
        assert(sector && heap.sectors == 1);
        hkpAgent1nSector* borrowed[] = {sector};
        Sectors list(borrowed);
        auto& allocator = Q99{}.get(&list);
        assert(&allocator == &heap);
        list.GrowArrayCapacity(allocator, 1);
        assert(list.data() == borrowed);
        list.GrowArrayCapacity(allocator, 2);
        assert(list.getCapacity() >= 2 && list.data() != borrowed);
        assert(list.data()[0] == sector && borrowed[0] == sector);
        auto** inserted = list._expandAt(allocator, 0, 1);
        assert(inserted == list.data() && inserted[1] == sector);
        *inserted = nullptr;
        inserted = list._expandAt(allocator, 0, 1);
        assert(inserted == list.data() && !inserted[1] && inserted[2] == sector);
        assert(borrowed[0] == sector);
        allocator.bufFree(list.data(), list.getCapacity() * sizeof(sector));
        hkpAgent1nSector::operator delete(sector);
        assert(!heap.sectors);
    }
    checkSplitStorage(heap);
    dispatcher.ptr()->m_kAgent3FunctionTable[3].m_pAgent3DestroyFuncs = destroyed;
    for (auto& col : sides) {
        auto& array = col.ptr()->m_collisionEntries;
        int bytes = 16 * sizeof(Key);
        array.m_data = static_cast<char*>(heap.bufAlloc(bytes));
        array.m_iCapacityState = bytes / sizeof(Key);
    }
    {
        hkpAgentNnTrack dest, src;
        auto* hole = append(dest, 0);
        for (int i = 1; i < 8; ++i) append(src, i);
        auto* transferred = src.m_sectors[0];
        assert(heap.sectors == 3);
        _hkAgentNnMachine_AppendTrack(&dest, &src);
        assert(heap.sectors == 2 && src.m_sectors.getSize() == 0 && src.m_bytesUsedInLastSector == 512);
        assert(dest.m_sectors.getSize() == 2 && dest.m_sectors[1] == transferred);
        assert(dest.m_bytesUsedInLastSector == 512);
        for (int i = 0; i < 8; ++i) {
            auto* slot = reinterpret_cast<unsigned char*>(keys(0)[i].m_pAgentEntry);
            assert(slot[127] == i && keys(0)[i].m_pAgentEntry == keys(1)[i].m_pAgentEntry);
        }
        // Tail in the sector pool (id 4) differs from tail in both key arrays (id 7).
        hkAgentNnMachine_DestroyAgent(&dest, hole, dispatcher.ptr(), owner.ptr());
        assert(seen == 1 && reinterpret_cast<unsigned char*>(hole)[127] == 4);
        for (int i = 0; i < 2; ++i) {
            assert(keys(i)[4].m_pAgentEntry == reinterpret_cast<NarrowPhaseAgentEntry*>(hole));
            auto* moved = reinterpret_cast<hkpAgentNnEntry*>(keys(i)[0].m_pAgentEntry);
            assert(reinterpret_cast<unsigned char*>(moved)[127] == 7);
            assert(moved->m_agentIndexOnCollidable[1-i] == 0);
        }
        hkAgentNnMachine_DestroyTrack(&dest, dispatcher.ptr(), owner.ptr());
        assert(seen == 255 && heap.sectors == 0 && dest.m_sectors.getSize() == 0);
        assert(dest.m_bytesUsedInLastSector == 512);
    }
    for (auto& col : sides) {
        auto& arr = col.ptr()->m_collisionEntries;
        assert(arr.getSize() == 0 && arr.getCapacity() == 4);
        heap.bufFree(arr.m_data, arr.getCapacity() * sizeof(Key));
    }
    checkSplit(heap, false, 0, "", "");
    checkSplit(heap, false, 3, "12", "0");
    checkSplit(heap, false, 9, "124567", "038");
    checkSplit(heap, true, 9, "712645", "083");
    hkMemoryRouter::replaceInstance(nullptr);
}
