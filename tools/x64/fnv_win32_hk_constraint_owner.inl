#include "fnv_win32_hk_constraint_ops.h"
#include "hkpSimulationIsland.h"
#include "hkpConstraintInstance.h"
#include "hkpEntity.h"

// PC RTTI: concrete owner 010CCEBC, island 010CCF28, deferred 010D3DF8.
// The base slots really are ret 4, ret 4, ret 8, ret at A89AF0,
// A89AF0, D070A0, A29680. Only the last is shared by all three.
void hkpConstraintOwner::addConstraintToCriticalLockedIsland(hkpConstraintInstance*) {}
void hkpConstraintOwner::removeConstraintFromCriticalLockedIsland(hkpConstraintInstance*) {}
void hkpConstraintOwner::addCallbackRequest(hkpConstraintInstance*, int) {}
void hkpConstraintOwner::checkAccessRw() {}

static_assert(offsetof(hkpConstraintInstance, m_entities) == 0x14);
static_assert(offsetof(hkpConstraintInstance, m_internal) == 0x30);
static_assert(offsetof(hkpEntity, m_world) == 8);

// @fnv 0x00d070c0
void hkpSimulationIsland::addConstraintToCriticalLockedIsland(hkpConstraintInstance* c)
{
    hkpWorldOperationUtil_addConstraintToCriticalLockedIsland(
        static_cast<hkpWorld*>(c->m_entities[0]->m_world), c);
}

// @fnv 0x00d070e0
void hkpSimulationIsland::removeConstraintFromCriticalLockedIsland(hkpConstraintInstance* c)
{
    hkpWorldOperationUtil_removeConstraintFromCriticalLockedIsland(
        static_cast<hkpWorld*>(c->m_entities[0]->m_world), c);
}

// @fnv 0x00d07100
void hkpSimulationIsland::addCallbackRequest(hkpConstraintInstance* c, int bits)
{
    reinterpret_cast<unsigned char*>(c->m_internal)[0x12] |= static_cast<unsigned char>(bits);
}
