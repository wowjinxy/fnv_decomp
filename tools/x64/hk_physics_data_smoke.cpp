#include <cassert>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkpPhysicsData.h>
#include <hkMemoryRouter.h>
#include <hkpWorldCinfo.h>
#include <original_aggregate_initializers_o2.h>
#include <fnv_win32_hk_physics_info.inl>

static int step;
struct Heap final : bhkMemoryAllocator {
    void* config = nullptr;
    void* buffer = nullptr;
    void* owner = nullptr;
    void blockFree(void* p, int n) override {
        if (p == config) {
            assert(++step == 4 && n == 0xf0);
            config = nullptr;
        } else if (p == owner) {
            assert(++step == 8 && n == 0x8018);
            owner = nullptr;
        }
        bhkMemoryAllocator::blockFree(p, n);
    }
    void bufFree(void* p, int n) override {
        assert(p == buffer && n == 16 && ++step == 7);
        buffer = nullptr;
        bhkMemoryAllocator::bufFree(p, n);
    }
};

// Only the reference-count and virtual destruction interfaces are exercised.
struct Token final : hkReferencedObject {
    int expected;
    explicit Token(int order) : expected(order) {}
    ~Token() override { assert(++step == expected); }
};

int main()
{
    hkMemoryRouter router;
    Heap heap;
    hkMemoryRouter::replaceInstance(&router);
    router.setHeap(&heap);
    auto& fields = g_01268b84.e;
    assert(!std::strcmp(static_cast<const char*>(fields[0]), "hkpPhysicsData"));
    assert(fields[4] == &typeid(hkpPhysicsData) && reinterpret_cast<unsigned>(fields[5]) == 24);
    assert(!std::strcmp(typeid(hkpPhysicsData).raw_name(), ".?AVhkpPhysicsData@@"));
    auto finish = reinterpret_cast<void(__cdecl*)(int*)>(const_cast<void*>(fields[1]));
    auto cleanup = reinterpret_cast<void(__cdecl*)(void*)>(const_cast<void*>(fields[2]));
    finish(nullptr);
    alignas(hkpPhysicsData) unsigned char saved[24]{};
    int words[] = {0, 0x00030000, 0, 0, 0, int(0x80000004u)};
    std::memcpy(saved, words, sizeof(saved));
    finish(reinterpret_cast<int*>(saved));
    assert(!std::memcmp(saved, &fields[3], sizeof(void*)));
    assert(!std::memcmp(saved + 4, words + 1, 20));
    cleanup(saved);
    {
        hkpPhysicsData data;
        assert(!data.m_worldCinfo && data.getReferenceCount() == 1);
        assert(!data.m_systems.m_data && !data.m_systems.m_iElementCount);
        assert(data.m_systems.m_iCapacityState == 0x80000000u);
    }
    auto* data = new hkpPhysicsData;
    heap.owner = data;
    assert(data->m_memSizeAndFlags == 0x18);
    auto* config = data->snapshotConfig();
    heap.config = config;
    assert(config == data->snapshotConfig() && config->getReferenceCount() == 1);
    assert(config->m_memSizeAndFlags == 0xf0 && !config->m_memoryWatchDog);
    assert(!config->m_collisionFilter && !config->m_convexListFilter && config->m_gravity.y == -9.8f);
    config->m_memoryWatchDog = reinterpret_cast<hkWorldMemoryAvailableWatchDog*>(new Token(1));
    config->m_convexListFilter = reinterpret_cast<hkpConvexListFilter*>(new Token(2));
    config->m_collisionFilter = reinterpret_cast<hkpCollisionFilter*>(new Token(3));
    auto* held = new Token(9);
    held->addReference();
    auto& list = data->m_systems;
    int bytes = 16;
    heap.buffer = heap.bufAlloc(bytes);
    assert(bytes == 16);
    list.m_data = static_cast<hkpPhysicsSystem**>(heap.buffer);
    list.m_iElementCount = 3;
    list.m_iCapacityState = 0x40000004;
    list.m_data[0] = reinterpret_cast<hkpPhysicsSystem*>(new Token(5));
    list.m_data[1] = reinterpret_cast<hkpPhysicsSystem*>(held);
    list.m_data[2] = reinterpret_cast<hkpPhysicsSystem*>(new Token(6));
    data->m_memSizeAndFlags |= 0x8000;
    data->removeReference();
    assert(step == 8 && !heap.buffer && !heap.owner && !heap.config);
    assert(held->getReferenceCount() == 1);
    hkpPhysicsSystem* borrowed[] = {reinterpret_cast<hkpPhysicsSystem*>(held)};
    {
        words[3] = reinterpret_cast<int>(borrowed);
        words[4] = 1;
        std::memcpy(saved, words, sizeof(saved));
        finish(reinterpret_cast<int*>(saved));
        assert(!std::memcmp(saved + 4, words + 1, 20));
        cleanup(saved);
    }
    assert(step == 9);
    hkMemoryRouter::replaceInstance(nullptr);
}
