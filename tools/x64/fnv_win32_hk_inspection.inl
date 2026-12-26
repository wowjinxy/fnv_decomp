#include "hkpPhysicsSystem.h"

static_assert(sizeof(hkpPhysicsSystem) == 0x44);
static_assert(offsetof(hkpPhysicsSystem, m_rigidBodies) == 8);
static_assert(offsetof(hkpPhysicsSystem, m_constraints) == 0x14);
static_assert(offsetof(hkpPhysicsSystem, m_actions) == 0x20);
static_assert(offsetof(hkpPhysicsSystem, m_phantoms) == 0x2c);

namespace FnvPhysics {
// CD22F0 and CD2080 each take one reference from C929E0. Re-read the
// array size on each callback, then release the snapshot before unlocking.
template<class System, class Listener>
static void inspect(System* snapshot, void (Listener::*event)(void*),
                    Listener* entities, Listener* phantoms, Listener* actions, Listener* constraints)
{
    for (int i = 0; i < snapshot->m_rigidBodies.getSize(); ++i)
        (entities->*event)(snapshot->m_rigidBodies[i]);
    for (int i = 0; i < snapshot->m_phantoms.getSize(); ++i)
        (phantoms->*event)(snapshot->m_phantoms[i]);
    for (int i = 0; i < snapshot->m_actions.getSize(); ++i)
        (actions->*event)(snapshot->m_actions[i]);
    for (int i = 0; i < snapshot->m_constraints.getSize(); ++i)
        (constraints->*event)(snapshot->m_constraints[i]);
    snapshot->removeReference();
}
}
