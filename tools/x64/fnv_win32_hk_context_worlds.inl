// Non-owning Win32 view. Array storage belongs to the context; CD2690
// releases it after unregistering each world. The owner and deletion
// callbacks enter on different subobjects, not the primary receiver.
#include "hkpPhysicsContextWorldListener.h"
namespace FnvPhysics {
using WorldObserver = hkpPhysicsContextWorldListener;
static_assert(sizeof(WorldObserver) == 4);

struct ProcessView {
    void* table;
    hkVisualDebugger* owner;
    char monitors[0x48];
    void setOwner(hkVisualDebugger*);
};
struct DeletionView {
    void* table;
    void worldDeletedCallback(hkpWorld*);
};
struct ContextView {
    char referenced[8];
    ProcessView process;
    DeletionView deletion;
    void* listeners[4];
    hkArrayBase<hkpWorld*> worlds;
    char configurations[12];
    hkArrayBase<WorldObserver*> observers;

    int findWorld(hkpWorld*) const;
    void addWorldAddedListener(WorldObserver*);
    void removeWorldAddedListener(WorldObserver*);
    void addWorld(hkpWorld*);
    void removeWorld(hkpWorld*);
    void addForInspection(hkpWorld*);
    void removeFromInspection(hkpWorld*);
};
static_assert(offsetof(ContextView, process) == 8 && offsetof(ProcessView, owner) == 4);
static_assert(offsetof(ContextView, deletion) == 0x58);
static_assert(offsetof(ContextView, worlds) == 0x6c);
static_assert(offsetof(ContextView, configurations) == 0x78);
static_assert(offsetof(ContextView, observers) == 0x84 && sizeof(ContextView) == 0x90);

template<class T>
static void append(hkArrayBase<T*>& array, T* value)
{
    auto& router = hkMemoryRouter::getInstance();
    if (array.getSize() == array.getCapacity())
        hkArrayUtil::_reserveMore(router.heap(), &array, sizeof(T*));
    array.m_data[array.m_iElementCount++] = value;
}

// @fnv 0x00cd2050
int ContextView::findWorld(hkpWorld* world) const
{
    return worlds.indexOf(world);
}

// @fnv 0x00cd2470
void ContextView::addWorldAddedListener(WorldObserver* observer)
{
    if (observers.indexOf(observer) < 0)
        append(observers, observer);
}

// @fnv 0x00cd2210
void ContextView::removeWorldAddedListener(WorldObserver* observer)
{
    int index = observers.indexOf(observer);
    if (index >= 0) observers.removeAt(index);
}

// @fnv 0x00cd2530
void ContextView::addWorld(hkpWorld* world)
{
    if (findWorld(world) >= 0) return;
    world->hkpWorld_addWorldDeletionListener(&deletion);
    append(worlds, world);
    for (int i = 0; i < observers.getSize(); ++i)
        observers[i]->WorldAddedCallback(world);
    addForInspection(world);
}

// @fnv 0x00cd2260
void ContextView::removeWorld(hkpWorld* world)
{
    int index = findWorld(world);
    if (index < 0) return;
    FnvWorld::removeWorldDeletionListener(world, &deletion);
    for (int i = 0; i < observers.getSize(); ++i)
        observers[i]->WorldRemovedCallback(world);
    removeFromInspection(world);
    worlds.removeAt(index);
}

// @fnv 0x00cd2460
void DeletionView::worldDeletedCallback(hkpWorld* world)
{
    auto* context = reinterpret_cast<ContextView*>(reinterpret_cast<char*>(this) - offsetof(ContextView, deletion));
    context->removeWorld(world);
}

// @fnv 0x00cd24d0
void ProcessView::setOwner(hkVisualDebugger* next)
{
    auto* context = reinterpret_cast<ContextView*>(reinterpret_cast<char*>(this) - offsetof(ContextView, process));
    if (owner)
        for (int i = 0; i < context->worlds.getSize(); ++i)
            context->removeFromInspection(context->worlds[i]);
    owner = next;
    if (owner)
        for (int i = 0; i < context->worlds.getSize(); ++i)
            context->addForInspection(context->worlds[i]);
}
}
