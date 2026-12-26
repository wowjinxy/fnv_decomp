#include <cassert>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <fnv_win32_hk_union_find.inl>
#include <fnv_win32_hk_connectivity.inl>
#include <reindex.inl>

struct Heap : bhkMemoryAllocator {
    int allocations = 0, frees = 0, granted = 0;
    void* live = nullptr;
    void* bufAlloc(int& bytes) override {
        assert(!live && bytes > 0);
        ++allocations;
        bytes += 8; // caller must free the rounded size
        granted = bytes;
        return live = blockAlloc(bytes);
    }
    void bufFree(void* p, int bytes) override {
        assert(live && live == p && bytes == granted);
        ++frees;
        blockFree(p, bytes);
        live = nullptr;
    }
};

template<class T> static void checkPointerArray(Heap& heap) {
    int before = heap.frees;
    T* pointer = reinterpret_cast<T*>(&before);
    {
        hkInplaceArray<T*, 1> borrowed;
        borrowed.m_storage[0] = pointer;
        borrowed.m_iElementCount = 1;
    }
    assert(heap.frees == before);
    {
        hkInplaceArray<T*, 1> grown;
        grown.m_data[0] = pointer;
        grown.m_iElementCount = 1;
        hkArrayUtil::_reserveMore(heap, &grown, sizeof(T*));
        assert(grown.m_data[0] == pointer);
    }
    assert(heap.frees == before + 1 && !heap.live);
}

static void checkGroups(Heap& heap, Heap& temp) {
    int storage[10]{}, *parents = storage;
    hkUnionFind find(&parents, 10);
    for (int i : storage) assert(i == -1);
    find.Union(7, 6);
    find.Union(6, 5);
    find.Union(5, 4);
    assert(storage[7] == 6 && storage[6] == 5 && storage[4] == -4);
    assert(find.FindRoot(7) == 4 && storage[7] == 4 && storage[6] == 4);
    find.Union(7, 6);
    find.Union(4, 2);
    find.Union(3, 1);
    find.Union(9, 8);
    assert(storage[2] == -5 && storage[4] == 2 && storage[1] == -2);
    int initial[2]{};
    hkArrayBase<int> groups(initial, 0, 2);
    find.assignGroups(groups);
    assert(groups.getSize() == 4 && groups.getCapacity() == 6);
    assert(heap.live == groups.m_data && groups[0] == 1 && groups[1] == 2 && groups[2] == 5 && groups[3] == 2);
    assert(find.moveBiggestGroupToIndexZero(groups) == 2);
    assert(!temp.live && temp.frees == 1 && groups[0] == 5 && groups[2] == 1);
    assert(find.moveBiggestGroupToIndexZero(groups) == 0 && temp.frees == 1);
    const int ordered[] = {2,1,0,1,0,0,0,0,3,3};
    assert(!std::memcmp(storage, ordered, sizeof(storage)));
    int mapValues[] = {1,0,0,1}, *map = mapValues;
    find.reindex(&map, 2, groups);
    assert(groups.getSize() == 2 && groups[0] == 3 && groups[1] == 7);
    const int merged[] = {0,0,1,0,1,1,1,1,1,1};
    assert(!std::memcmp(storage, merged, sizeof(storage)));
    assert(temp.frees == 2 && !temp.live);
    heap.bufFree(groups.m_data, groups.getCapacity() * sizeof(int));

    int tied[] = {2,2};
    hkArrayBase<int> pair(tied, 2, 2);
    assert(find.moveBiggestGroupToIndexZero(pair) == 0 && temp.frees == 2);
    int grow[] = {0,2}, *mapping = grow;
    find.reindex(&mapping, 3, pair);
    assert(pair.getCapacity() == 6 && pair.getSize() == 3);
    assert(pair[0] == 2 && pair[1] == 0 && pair[2] == 2);
    assert(!temp.live && temp.frees == 3);
    heap.bufFree(pair.m_data, pair.getCapacity() * sizeof(int));
}

template<class T> struct Fixture {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* ptr() { return reinterpret_cast<T*>(bytes); }
};

// Only the PC GetEntities slot is populated in this action fixture.
struct Action {
    void** vtable;
    hkpEntity* first;
    hkpEntity* second;
    hkpEntity* fixed;
    int calls;
    static void __fastcall get(Action* self, void*, hkArray<hkpEntity*>& items) {
        assert(items.getSize() == 0);
        if (!self->calls++) {
            assert(items.getCapacity() == 10);
            hkArrayUtil::_reserve(hkMemoryRouter::getInstance().heap(), &items, 12, sizeof(void*));
            for (int i = 0; i < 12; ++i) items.m_data[i] = self->fixed;
            items.m_iElementCount = 12;
        } else {
            assert(items.getCapacity() == 14);
            items.m_data[0] = self->fixed;
            items.m_data[1] = self->first;
            items.m_data[2] = self->fixed;
            items.m_data[3] = self->second;
            items.m_iElementCount = 4;
        }
    }
};

static void checkConnectivity(Heap& heap, hkMemoryRouter& router) {
    Fixture<hkpSimulationIsland> island;
    Fixture<hkpEntity> bodies[5];
    hkpEntity* nodes[5];
    for (int i = 0; i < 5; ++i) {
        nodes[i] = bodies[i].ptr();
        nodes[i]->m_storageIndex = static_cast<unsigned short>(i);
        nodes[i]->m_kCollidable.m_ownerOffset = -16;
    }
    nodes[4]->m_motion.m_type.m_storage = 5;
    nodes[4]->m_storageIndex = 0xffff;
    auto* target = island.ptr();
    target->entities = {nodes, 4, 0x80000005u};
    FnvConnectivity::Key pairs[2] = {{nullptr, &nodes[4]->m_kCollidable}, {nullptr, &nodes[1]->m_kCollidable}};
    auto& keys = nodes[0]->m_kCollidable.m_collisionEntries;
    keys.m_data = reinterpret_cast<char*>(pairs);
    keys.m_iElementCount = 2;
    FnvConnectivity::Constraint constraints[3]{};
    constraints[0].bodies[0] = nodes[4];
    constraints[0].bodies[1] = nodes[2];
    constraints[1].bodies[0] = nodes[0];
    constraints[1].bodies[1] = nodes[4];
    constraints[2].bodies[0] = nodes[1];
    constraints[2].bodies[1] = nodes[2];
    nodes[1]->m_constraintsMaster.m_data = constraints;
    nodes[1]->m_constraintsMaster.m_iElementCount = 3;
    int links[4], *parents = links;
    hkUnionFind find(&parents, 4);
    assert(!target->isFullyConnected(find));
    assert(links[0] == -3 && links[3] == -1);
    void* table[5] = {nullptr, nullptr, nullptr, nullptr, reinterpret_cast<void*>(&Action::get)};
    Action action{table, nodes[2], nodes[3], nodes[4], 0};
    auto* p = reinterpret_cast<hkpAction*>(&action);
    hkpAction* actions[] = {nullptr, p, p};
    target->actions = {actions, 3, 0x80000003u};
    alignas(128) unsigned char stack[256];
    std::memset(stack, 0xa5, sizeof(stack));
    router.m_stack.m_next = stack;
    int before = heap.frees;
    assert(target->isFullyConnected());
    assert(router.m_stack.m_next.val() == stack && stack[16] == 0xa5);
    assert(action.calls == 2 && !heap.live && heap.frees == before + 1);
    action.calls = 0;
    action.second = nodes[1];
    assert(!target->isFullyConnected());
    assert(action.calls == 2 && !heap.live && heap.frees == before + 2);
    target->entities.count = 3;
    assert(target->isFullyConnected());
    target->entities.count = 2;
    assert(target->isFullyConnected());
    assert(action.calls == 2 && heap.frees == before + 2);
    assert(router.m_stack.m_next.val() == stack);
}

int main() {
    Heap heap, temp;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setTemp(&temp);
    hkMemoryRouter::replaceInstance(&router);
    checkGroups(heap, temp);
    checkConnectivity(heap, router);
    checkPointerArray<hkpEntity>(heap);
    checkPointerArray<hkpAgentNnSector>(heap);
    checkPointerArray<hkpAction>(heap);
    assert(!heap.live && !temp.live);
    hkMemoryRouter::replaceInstance(nullptr);
}
