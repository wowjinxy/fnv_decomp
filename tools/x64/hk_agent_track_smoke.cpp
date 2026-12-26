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

int main()
{
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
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
    hkMemoryRouter::replaceInstance(nullptr);
}
