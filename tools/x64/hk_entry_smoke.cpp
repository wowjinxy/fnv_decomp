#include <cassert>
#include <cstdlib>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkMemoryRouter.h>
#include <original_aggregate_initializers_o2.h>
#include <registration.inl>
#include <fnv_win32_hk_entry_info.inl>
#include <fnv_win32_hk_collision_entry.h>
// The lookup compares identities only. Distinct test keys must never execute.
static void unexpected(int id) { std::exit(id); }
#define KEY(fn, id) static void fn() { unexpected(id); }
KEY(hkBoxBoxAgent3_process, 1)
KEY(hkCapsuleTriangleAgent3_process, 2)
KEY(hkPredGskAgent3_process, 3)
KEY(hkPredGskCylinderAgent3_process, 4)
KEY(hkConvexListAgent3_process, 5)
KEY(hkListAgent3_process, 6)
KEY(hkBvTreeAgent3_process, 7)
KEY(process_00d35770, 8)
KEY(hkpCollectionAgent3_process, 9)
#undef KEY
#include <entry_types.inl>
static DCD6A0AgentFunc keys[] = {nullptr, hkBoxBoxAgent3_process, hkCapsuleTriangleAgent3_process,
    hkPredGskAgent3_process, hkPredGskCylinderAgent3_process, hkConvexListAgent3_process,
    hkListAgent3_process, hkBvTreeAgent3_process, process_00d35770, hkpCollectionAgent3_process};
#include <track_address.inl>
#include <fnv_win32_hk_track.inl>
#include <decode.inl>
#include <fnv_win32_hk_serialize_entry.inl>
#include <fnv_win32_hk_restore_entry.inl>

using Entry = hkpSerializedAgentNnEntry;
struct Heap : bhkMemoryAllocator {
    int n = 0;
    void* freed[32]{};
    int sizes[32]{};
    void blockFree(void* p, int bytes) override {
        assert(n < 32);
        freed[n] = p;
        sizes[n++] = bytes;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

static void registration()
{
    auto& record = g_0126b510;
    assert(!strcmp(static_cast<const char*>(record.e[0]), "hkpSerializedAgentNnEntry"));
    assert(record.e[4] == &typeid(Entry) && reinterpret_cast<size_t>(record.e[5]) == 320);
    auto finish = reinterpret_cast<void(__cdecl*)(void*, int)>(record.e[1]);
    auto clean = reinterpret_cast<void(__cdecl*)(void*)>(record.e[2]);
    finish(nullptr, 1);
    alignas(16) unsigned char storage[320];
    memset(storage, 0xcd, sizeof(storage));
    auto* entry = ::new(storage) Entry;
    assert(entry->getReferenceCount() == 1 && !entry->m_bodyA && !entry->m_bodyB);
    assert(entry->m_bodyAId == ~0ul && entry->m_bodyBId == ~0ul && !entry->m_useEntityIds);
    for (int offset : {4,5,0x19,0x22,0x2f,0x74,0x113,0x134,0x13f}) assert(storage[offset] == 0xcd);
    assert(entry->m_atom.m_type == 22 && !entry->m_atom.m_info && entry->m_atom.unk12 == 3);
    for (int i=0x34; i<0x50; ++i) assert(!storage[i]);
    assert(!memcmp(entry->m_endianCheckBuffer, "\3\1\0\0", 4) && entry->m_version == 1);
    entry->~Entry();
    for (int f : {0, 1, 2}) {
        memset(storage, 0xcd, sizeof(storage));
        storage[0x28] = f == 2 ? 250 : 1;
        storage[0x29] = 9;
        unsigned char expected[320];
        memcpy(expected, storage, sizeof(storage));
        memcpy(expected, &record.e[3], 4);
        if (f) expected[0x2a] = f == 2 ? 32 : 60;
        finish(storage, f);
        assert(!memcmp(storage, expected, sizeof(storage)));
        memset(storage + 8, 0, 16);
        clean(storage); // poison capacities are non-owning
    }
}

static void tracks(Heap& heap)
{
    heap.n = 0;
    auto* entry = new Entry;
    assert(entry->m_memSizeAndFlags == 320);
    auto& t = entry->m_trackInfo;
    auto* child = ::new(heap.blockAlloc(32)) hkpSerializedSubTrack1nInfo;
    auto* sector = static_cast<hkpAgent1nSector*>(heap.blockAlloc(512));
    hkpAgent1nSector* borrowed[] = {sector};
    child->m_sectors.m_data = borrowed;
    child->m_sectors.m_iElementCount = 1;
    child->m_sectors.m_iCapacityState = 0x80000001;
    t.m_sectors.reserve(2);
    t.m_sectors.m_iElementCount = 2;
    t.m_sectors[0] = nullptr;
    t.m_sectors[1] = sector;
    t.m_subTracks.reserve(2);
    t.m_subTracks.m_iElementCount = 2;
    t.m_subTracks[0] = child;
    t.m_subTracks[1] = nullptr;
    void* expected[] = {sector, child, t.m_subTracks.m_data, t.m_sectors.m_data, entry};
    entry->removeReference();
    assert(heap.n == 5 && !memcmp(heap.freed, expected, sizeof(expected)));
    assert(heap.sizes[0] == 512 && heap.sizes[1] == 32 && heap.sizes[4] == 320);
}

struct Body : hkReferencedObject {
    S_00dcdd80_Collidable part{};
    Body() {
        part.m_iOwnerOffset = -8;
        part.m_type = 1;
    }
};
static_assert(offsetof(Body, part) == 8);
static int rejected;
static int __fastcall managerType(ContactManagerView*, void*) { return rejected; }
static unsigned long id(hkpEntity* e) { return reinterpret_cast<unsigned long>(e) ^ 0x5a; }

static void save(Heap& heap)
{
    auto* a = new Body;
    auto* b = new Body;
    struct {
        hkpSimpleContactConstraintAtom header;
        unsigned char points[64], properties[20];
    } data{};
    data.header.m_numReservedContactPoints = 2;
    data.header.m_contactPointPropertiesStriding = 20;
    memset(data.points, 3, 32);
    memset(data.properties, 7, 20);
    unsigned char ids[] = {4, 5, 6};
    void* slots[14]{};
    slots[13] = reinterpret_cast<void*>(&managerType);
    ContactManagerView manager{};
    manager.table = slots;
    manager.ids = ids;
    manager.idCount = 3;
    manager.atom = &data.header;
    S_00dcdd80_Item item{0,0,&manager,0,&a->part,&b->part};
    ContactSaveInput input{0, id};
    for (int mode : {0, 7}) {
        heap.n = 0;
        auto* out = new Entry;
        auto run = [&] { return hkpSaveContactPointsUtil_serializeCollisionEntry(&input, &item, 0, out); };
        input.flag = mode;
        data.header.m_numContactPoints = 0;
        assert(run() == 1);
        data.header.m_numContactPoints = 1;
        rejected = 1;
        assert(run() == 1);
        rejected = 0;
        item.unk00 = 6;
        assert(run() == 1 && !out->m_bodyA && !out->m_cpIdMgr.m_data);
        item.unk00 = 1;
        assert(!run() && !out->m_agentType && !memcmp(&item, out->m_nnEntryData, 16));
        assert(out->m_useEntityIds.m_cBooleanValue == mode);
        assert(!memcmp(&out->m_atom, &data.header, 48));
        assert(out->m_cpIdMgr.getSize() == 3 && !memcmp(out->m_cpIdMgr.m_data, ids, 3));
        assert(out->m_propertiesStream.getSize() == 20 && !memcmp(out->m_propertiesStream.m_data, data.properties, 20));
        assert(out->m_contactPoints.getSize() == 1 && !memcmp(out->m_contactPoints.m_data, data.points, 32));
        if (mode) {
            assert(!out->m_bodyA && !out->m_bodyB);
            assert(out->m_bodyAId == id(reinterpret_cast<hkpEntity*>(a)));
            assert(out->m_bodyBId == id(reinterpret_cast<hkpEntity*>(b)));
        }
        assert(a->getReferenceCount() == (mode ? 1 : 2) && b->getReferenceCount() == a->getReferenceCount());
        out->removeReference();
        assert(a->getReferenceCount() == 1 && b->getReferenceCount() == 1);
    }
    a->removeReference();
    b->removeReference();
}

static void nested(Heap& heap)
{
    DCD6A0Context dispatch{};
    auto* input = &dispatch;
    for (int type : {5, 6}) {
        dispatch.m_entries[0].m_key = keys[type];
        for (int command : {1, 6}) {
            heap.n = 0;
            ContactSector blank{}, parent{}, leaf{};
            leaf.bytesAllocated = 16;
            leaf.data[0] = command;
            leaf.data[495] = 0x77;
            parent.bytesAllocated = 64;
            parent.data[0] = 1;
            parent.data[16] = 2;
            parent.data[19] = 48;
            parent.data[495] = 0x5a;
            hkpAgent1nSector* top[] = {reinterpret_cast<hkpAgent1nSector*>(&blank),
                                       reinterpret_cast<hkpAgent1nSector*>(&parent)};
            hkpAgent1nSector* bottom[] = {reinterpret_cast<hkpAgent1nSector*>(&leaf)};
            int offset = type == 5 ? 48 : 32;
            using Sectors = hkArray<hkpAgent1nSector*>;
            auto* embedded = ::new(parent.data + offset) Sectors(bottom, 1, 1);
            Sectors roots(top, 2, 2);
            {
                hkpSerializedTrack1nInfo out;
                const int result = hkpSaveContactPointsUtil_serialize1nTrack(&roots, &input, &out);
                assert(result == (command == 6));
                assert(out.m_sectors.getSize() == (result ? 1 : 2));
                assert(out.m_subTracks.getSize() == (result ? 0 : 1));
                if (!result) {
                    auto* child = out.m_subTracks[0];
                    assert(child->sectorIndex == 1 && child->offsetInSector == offset);
                    assert(child->m_sectors.getSize() == 1 && !child->m_subTracks.getSize());
                    assert(child->m_sectors[0] != bottom[0] && out.m_sectors[1] != top[1]);
                    assert(!memcmp(child->m_sectors[0], &leaf, 512));
                    assert(!memcmp(out.m_sectors[1], &parent, 512));
                    Sectors restored;
                    assert(!hkpSaveContactPointsUtil_deserialize1nTrack(&out, &input, &restored));
                    assert(restored.getSize() == 2 && restored[1] != out.m_sectors[1]);
                    auto* sector = reinterpret_cast<ContactSector*>(restored[1]);
                    auto* copy = reinterpret_cast<Sectors*>(sector->data + offset);
                    assert(sector->data[495] == 0x5a && copy->getSize() == 1);
                    assert(copy->m_data != bottom && copy->m_data != child->m_sectors.m_data);
                    assert((*copy)[0] != bottom[0] && (*copy)[0] != child->m_sectors[0]);
                    assert(!memcmp((*copy)[0], &leaf, 512));
                    heap.blockFree((*copy)[0], 512);
                    copy->~Sectors();
                    heap.blockFree(restored[0], 512);
                    heap.blockFree(restored[1], 512);
                }
            }
            assert(heap.n == (command == 6 ? 6 : 14));
            embedded->~Sectors();
        }
    }
}

static void restore()
{
    DCD6A0Context dispatch{};
    auto* input = &dispatch;
    Entry saved;
    memset(saved.m_nnEntryData, 0x41, 160);
    for (int command : {2, 4, 6}) {
        for (int type : {1, 4, 5, 6, 9}) {
            alignas(16) unsigned char live[144];
            memset(live, 0xab, sizeof(live));
            live[0] = command;
            live[1] = 0;
            auto run = [&] {
                return hkpSaveContactPointsUtil_deserializeEntry(&saved, type, &saved.m_trackInfo, &input, live);
            };
            dispatch.m_entries[0].m_key = nullptr;
            assert(run() == 1 && live[24] == 0xab);
            dispatch.m_entries[0].m_key = keys[type];
            if (command == 6) {
                assert(run() == 1 && live[24] == 0xab);
                continue;
            }
            assert(!run());
            assert(live[2] == (type <= 5 ? 0x41 : 0xab) && live[3] == live[2]);
            assert(live[23] == 0xab && live[24] == 0x41 && live[127] == 0x41 && live[128] == 0xab);
            int start = command == 2 ? 32 : 48;
            if (type >= 5) {
                using Sectors = hkArray<hkpAgent1nSector*>;
                auto* a = reinterpret_cast<Sectors*>(live + start + (type == 5 ? 16 : 0));
                assert(!a->m_data && !a->getSize() && a->m_iCapacityState == 0x80000000u);
                a->~Sectors();
            }
            if (type == 5) {
                saved.m_nnEntryData[start+11] |= 32;
                assert(!run() && live[start+16] == 0x41);
                saved.m_nnEntryData[start+11] = 0x41;
            }
        }
    }
}

static int calls;
static void __cdecl releaseAgent(DCD6A0Item* live, void* data, int manager, int owner, DCD6A0Context* ctx)
{
    assert(data == reinterpret_cast<char*>(live) + (live->m_type == 2 ? 32 : 48));
    assert(manager == 13 && owner == 17 && ctx->m_entries[0].m_func == releaseAgent);
    ++calls;
}

static void destroyOld()
{
    DCD6A0Context ctx{};
    auto* input = &ctx;
    ctx.m_entries[0].m_func = releaseAgent;
    alignas(16) unsigned char storage[128]{};
    auto* live = ::new(storage) DCD6A0Item{};
    for (int type = 0; type <= 9; ++type) {
        ctx.m_entries[0].m_key = keys[type];
        for (int command : {2, 4, 6}) {
            live->m_type = command;
            calls = 0;
            assert(hkpSaveContactPointsUtil_destroyOldEntry(type + 1, &input, 13, 17, live) == 1);
            assert(!calls);
            int result = hkpSaveContactPointsUtil_destroyOldEntry(type, &input, 13, 17, live);
            bool valid = type && command != 6;
            assert(result == (valid ? 0 : 1) && calls == (valid ? 1 : 0));
        }
    }
}

int main()
{
    hkMemoryRouter router;
    Heap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    registration();
    tracks(heap);
    save(heap);
    nested(heap);
    restore();
    destroyOld();
    hkMemoryRouter::replaceInstance(nullptr);
}
