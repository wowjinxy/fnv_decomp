#pragma once
#include "hkpWorld.h"
#include "hkpWorldPostSimulationListener.h"

namespace FnvPhysics {
void attach(hkpWorld* world, hkpWorldPostSimulationListener* listener) {
    world->hkpWorld_addWorldPostSimulationListener(listener);
}
// C918E0: only registered listeners enter this path. Keep the hole;
// the world's reverse traversal compacts the list after notification.
void detach(hkpWorld* world, hkpWorldPostSimulationListener* listener) {
    static_assert(offsetof(hkpWorld, m_worldPostSimulationListeners) == 0x164);
    auto& list = world->m_worldPostSimulationListeners;
    list[list.indexOf(listener)] = nullptr;
}
}
