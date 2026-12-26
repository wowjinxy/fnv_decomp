#include "fnv_win32_hk_contacts.h"
#include <new>
#include <cstring>
#include <typeinfo>

namespace {
// DB7C20 / DFF1F0. Install the native vptr without resetting loaded data.
template<class T>
void __cdecl finishSystem(void* storage, int finishing)
{
    if (storage)
        ::new (storage) T(FinishingFlag(finishing));
}

// DB7C00 / DFF1D0 call slot zero with free-storage disabled.
template<class T>
void __cdecl cleanSystem(void* storage)
{
    static_cast<T*>(storage)->~T();
}

// DB7C40 / DFF220 probe before thread allocation is available. The
// finish-loaded constructor acquires no resources; do not free raw arrays.
template<class T>
void* systemTable()
{
    alignas(16) unsigned char storage[sizeof(T)]{};
    finishSystem<T>(storage, 0);
    void* table;
    std::memcpy(&table, storage, sizeof(table));
    return table;
}

template<class T>
Agg6 systemInfo(const char* name, void* table)
{
    return Agg6(name, reinterpret_cast<const void*>(&finishSystem<T>),
                reinterpret_cast<const void*>(&cleanSystem<T>), table,
                &typeid(T), reinterpret_cast<const void*>(sizeof(T)));
}
}

void* __cdecl getVtablehkpPhysicsSystem() { return systemTable<hkpPhysicsSystem>(); }
void* __cdecl getVtablehkpPhysicsSystemWithContacts() { return systemTable<hkpPhysicsSystemWithContacts>(); }

Agg6 g_01269b58 = systemInfo<hkpPhysicsSystem>("hkpPhysicsSystem", getVtablehkpPhysicsSystem());
