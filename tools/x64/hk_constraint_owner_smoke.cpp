#include <cassert>
#include <cstring>
#include <intrin.h>
#include <fnv_win32_monitor_slot.h>
#include <fnv_win32_hk_constraint_ops.h>
#include <fnv_native_havok_memory.h>
#include <hkMemoryRouter.h>
#include <hkpWorld.h>
#include <hkpSimulationIsland.h>
#include <hkpConstraintInstance.h>
#include <hkMonitorStream.h>
using DWORD = unsigned long;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
#include <callbacks.inl>

static hkpConstraintInstance* expected;
static int order;
struct Listener {
    virtual void unused() { assert(false); }
    virtual void added(void* c) { assert(c == expected); order = order * 10 + id; }
    virtual void removed(hkpConstraintInstance* c) { assert(c == expected); order = order * 10 + id + 2; }
    int id;
};

int main()
{
    alignas(hkpWorld) unsigned char worldData[sizeof(hkpWorld)]{};
    alignas(hkpSimulationIsland) unsigned char islandData[sizeof(hkpSimulationIsland)]{};
    alignas(hkpConstraintInstance) unsigned char data[sizeof(hkpConstraintInstance)]{};
    auto* island = reinterpret_cast<hkpSimulationIsland*>(islandData);
    expected = reinterpret_cast<hkpConstraintInstance*>(data);
    alignas(16) unsigned char internal[0x30]{};
    expected->m_internal = reinterpret_cast<ConstraintRuntimeInfo*>(internal);
    std::memset(internal, 0x20, sizeof(internal));
    island->hkpSimulationIsland::addCallbackRequest(expected, 0x1201);
    island->hkpSimulationIsland::addCallbackRequest(expected, 0x80);
    for (int i = 0; i < sizeof(internal); ++i)
        assert(internal[i] == (i == 0x12 ? 0xa1 : 0x20));

    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.m_debug = &heap;
    hkMemoryRouter::replaceInstance(&router);
    hkMonitorStream::init();
    hkMonitorStream::getInstance().resize(512);
    auto* world = reinterpret_cast<hkpWorld*>(worldData);
    Listener a, b;
    a.id = 1;
    b.id = 2;
    for (int remove = 0; remove < 2; ++remove) {
        void* entries[] = {nullptr, &a, nullptr, &b, nullptr};
        auto& listeners = world->m_constraintListeners;
        listeners.m_data = entries;
        listeners.m_iElementCount = 5;
        listeners.m_iCapacityState = int(0x80000005u);
        order = 0;
        if (remove) hkpWorldCallbackUtil_fireConstraintRemoved(world, expected);
        else hkpWorldCallbackUtil_fireConstraintAdded(world, expected);
        assert(order == (remove ? 43 : 21));
        assert(listeners.m_iElementCount == 2 && entries[0] == &a && entries[1] == &b);
    }
    hkMonitorStream::getInstance().quit();
    hkMemoryRouter::replaceInstance(nullptr);
}
