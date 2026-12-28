#pragma once

#include "fnv_x64.h"

// The Win32 lock-free containers share an owner prefix, not the operations
// on the resulting per-thread interface. Only slot one is used by registration.
namespace FnvThreadInterface {
struct Owner;
struct Entry {
    unsigned int threadId;
    void* value;
};
struct Manager {
    unsigned int capacity;
    unsigned long tlsIndex;
    Entry* entries;
    volatile long claimed;

    void* Get(Owner* owner);
    void* Add(Owner* owner);
    void Initialize(unsigned int count);
    void DestroyTaskEntries();
    void DestroyReferenceEntries();
    void* DisposeReference(unsigned flags);
    void DestroyMapEntries();
    void* DisposeMap(unsigned flags);
    void DestroyObstacleEntries();
    void* DisposeObstacle(unsigned int flags);
};
struct Owner {
    virtual void Reserved() = 0;
    virtual void* CreateInterface(unsigned int index) = 0;
    unsigned int words04[4];
    Manager* manager;
};
static_assert(sizeof(Entry) == 8 && offsetof(Entry, value) == 4);
static_assert(sizeof(Manager) == 0x10 && offsetof(Manager, tlsIndex) == 4);
static_assert(offsetof(Manager, entries) == 8 && offsetof(Manager, claimed) == 0xc);
static_assert(offsetof(Owner, manager) == 0x14);
}

// 00449F80 takes its only argument in ECX. The stack belongs to the
// subsequent map/queue operation, not to this accessor.
void* __fastcall LockFreeMap_GetInterface_0(FnvThreadInterface::Owner* owner);

namespace FnvThreadInterface {
template<class Interface>
inline Interface* Get(void* owner)
{
    return static_cast<Interface*>(LockFreeMap_GetInterface_0(static_cast<Owner*>(owner)));
}
}
