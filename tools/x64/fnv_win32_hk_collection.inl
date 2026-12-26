#include "fnv_win32_hk_collection.h"
#include "hkpEntity.h"
#include "hkpSimulationIsland.h"
#include "hkpPhysicsSystem.h"
#include "hkpWorld.h"

namespace FnvWorld {
static_assert(offsetof(hkpWorld, m_fixedIsland) == 0x20);
static_assert(offsetof(hkpWorld, m_activeSimulationIslands) == 0x28);
static_assert(offsetof(hkpWorld, m_inactiveSimulationIslands) == 0x34);
static_assert(offsetof(hkpWorld, m_phantoms) == 0x110);
static_assert(offsetof(hkpWorld, m_broadPhaseBorder) == 0x1bc);
static_assert(offsetof(hkpSimulationIsland, actions) == 0x38);
static_assert(offsetof(hkpSimulationIsland, entities) == 0x48);
static_assert(offsetof(hkpEntity, m_kCollidable) == 0x10);
static_assert(offsetof(hkpLinkedCollidable, m_pCollisionShape) == 0);
static_assert(offsetof(hkpEntity, m_constraintsMaster) == 0xac);

struct Modifier {
    unsigned short type;
    char reserved[0x12];
    Modifier* child;
};
struct Master {
    hkpConstraintInstance* constraint;
    char reserved[8];
    Modifier* atom;
    char tail[0x20];
};
struct Border {
    char reserved[0x18];
    hkpPhantom* sides[6];
};
static_assert(sizeof(Master) == 0x30 && offsetof(Master, atom) == 0xc);
static_assert(offsetof(Modifier, child) == 0x14 && offsetof(Border, sides) == 0x18);

// C926A0 / C92760: the first fixed entity can be the shapeless sentinel.
// Even a skipped sentinel counts for the split-system decision.
static void bodies(const hkpSimulationIsland& island, hkpPhysicsSystem& sys, bool fixed)
{
    for (int i = 0; i < island.entities.count; ++i) {
        auto* body = island.entities.data[i];
        if (!fixed || i || body->m_kCollidable.m_pCollisionShape)
            sys.AddShape(reinterpret_cast<hkpRigidBody*>(body));
    }
}

template<class Visit>
static void visit(const hkArray<void*>& islands, hkpPhysicsSystem& sys, Visit operation)
{
    for (int i = 0; i < islands.getSize(); ++i)
        operation(*static_cast<hkpSimulationIsland*>(islands[i]), sys);
}

static void movingBodies(const hkpSimulationIsland& island, hkpPhysicsSystem& sys)
{
    bodies(island, sys, false);
}

// C927F0. Master records only. Strip modifier atoms before filtering contacts.
static void constraints(const hkpSimulationIsland& island, hkpPhysicsSystem& sys)
{
    for (int i = 0; i < island.entities.count; ++i) {
        auto& list = island.entities.data[i]->m_constraintsMaster;
        for (int j = 0; j < list.m_iElementCount; ++j) {
            auto& rec = static_cast<Master*>(list.m_data)[j];
            auto* atom = rec.atom;
            while (atom->type >= 23)
                atom = atom->child;
            if (atom->type != 22)
                sys.hkpPhysicsSystem_addConstraint(rec.constraint);
        }
    }
}

static void actions(const hkpSimulationIsland& island, hkpPhysicsSystem& sys)
{
    for (int i = 0; i < island.actions.count; ++i)
        sys.hkpPhysicsSystem_addAction(island.actions.data[i]);
}

// C92950, C92860, C928C0. Only the final system gets these references.
static void extras(const hkpWorld& world, hkpPhysicsSystem& sys)
{
    const auto* border = static_cast<Border*>(world.m_broadPhaseBorder);
    for (int i = 0; i < world.m_phantoms.getSize(); ++i) {
        auto* p = world.m_phantoms[i];
        bool side = false;
        if (border)
            for (auto* entry : border->sides)
                if (entry == p) { side = true; break; }
        if (!side)
            sys.hkpPhysicsSystem_addPhantom(p);
    }
    visit(world.m_activeSimulationIslands, sys, constraints);
    visit(world.m_inactiveSimulationIslands, sys, constraints);
    visit(world.m_activeSimulationIslands, sys, actions);
    visit(world.m_inactiveSimulationIslands, sys, actions);
}

static bool inactive(const hkpWorld& world, hkpPhysicsSystem& sys)
{
    const auto* fixed = static_cast<hkpSimulationIsland*>(world.m_fixedIsland);
    if (fixed)
        bodies(*fixed, sys, true);
    const bool hasFixed = fixed && fixed->entities.count > 0;
    visit(world.m_inactiveSimulationIslands, sys, movingBodies);
    return hasFixed || world.m_inactiveSimulationIslands.getSize() > 0;
}

// C93B30 transfers the initial references to the caller's array.
void collectSystems(const hkpWorld* world, hkArray<hkpPhysicsSystem*>& out)
{
    auto* system = new hkpPhysicsSystem;
    if (inactive(*world, *system)) {
        system->m_active = false;
        out.pushBack(system);
        system = new hkpPhysicsSystem;
    }
    out.pushBack(system);
    visit(world->m_activeSimulationIslands, *system, movingBodies);
    extras(*world, *system);
}
}

// C929E0 / C927C0: a single snapshot reports actual active island presence.
hkpPhysicsSystem* hkpWorld::getWorldAsOneSystem() const
{
    auto* system = new hkpPhysicsSystem;
    FnvWorld::inactive(*this, *system);
    FnvWorld::visit(m_activeSimulationIslands, *system, FnvWorld::movingBodies);
    system->m_active = m_activeSimulationIslands.getSize() > 0;
    FnvWorld::extras(*this, *system);
    return system;
}
