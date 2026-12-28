#include "fnv_win32_hk_context_view.h"
namespace FnvPhysics {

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
