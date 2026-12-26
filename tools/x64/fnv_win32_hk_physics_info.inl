#include "hkpPhysicsData.h"
#include <cstring>
#include <new>
#include <typeinfo>

// @fnv 0x00d48350
void __cdecl Runtime_UpdateState_00d48350(int* storage)
{
    if (storage)
        ::new (static_cast<void*>(storage)) hkpPhysicsData(FinishingFlag(1));
}

// @fnv 0x00d48330
static void __cdecl cleanupPhysicsData(void* storage)
{
    static_cast<hkpPhysicsData*>(storage)->~hkpPhysicsData();
}

// @fnv 0x00d48360
void* __cdecl Object_GetGlobalObjectAddress_00d48360()
{
    // Class registration runs before the thread heap exists. No owned
    // resources are constructed by this finish-loaded constructor.
    alignas(hkpPhysicsData) unsigned char storage[sizeof(hkpPhysicsData)]{};
    auto* data = ::new (storage) hkpPhysicsData(FinishingFlag(1));
    void* table;
    std::memcpy(&table, data, sizeof(table));
    return table;
}

static_assert(sizeof(Agg6) == 24);
Agg6 g_01268b84("hkpPhysicsData", reinterpret_cast<const void*>(&Runtime_UpdateState_00d48350),
    reinterpret_cast<const void*>(&cleanupPhysicsData), Object_GetGlobalObjectAddress_00d48360(),
    &typeid(hkpPhysicsData), reinterpret_cast<const void*>(sizeof(hkpPhysicsData)));
