#pragma once
#include <cstddef>
class hkpCdBody;
class hkpCollisionDispatcher;
class hkpCollisionFilter;
struct CollisionAgentContext
{
    hkpCollisionDispatcher* m_pCollisionDispatcher;
    int m_unk04;
    int m_unk08;
    hkpCollisionFilter* m_pCollisionFilter;
    int unk10;
    int m_bCreatePredictiveAgents;
};
static_assert(offsetof(CollisionAgentContext, m_pCollisionFilter)==12, "collection filter");
void __cdecl hkpShapeCollectionAgent_staticLinearCast(
    const hkpCdBody*, const hkpCdBody*, const CollisionAgentContext*, void*, void*);
