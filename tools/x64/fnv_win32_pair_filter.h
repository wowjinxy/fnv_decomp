#pragma once

#include "fnv_win32_pair_map.h"
#include "hkReferencedObject.h"
#include "hkpCollidableCollidableFilter.h"
#include "hkpShapeCollectionFilter.h"
#include "hkpRayShapeCollectionFilter.h"
#include "hkpRayCollidableFilter.h"

class hkpCollisionFilter;
class hkpEntity;
struct hkBoolRet { char m_cBooleanValue; hkBoolRet(bool b) { m_cBooleanValue = (char)b; } };

// Use the actual secondary interfaces, as in the constraint-filter view.
// The over-aligned hkpCollisionFilter would round its derived class up to
// 0x50. D87C50 puts a listener at +40 and the allocation is only 0x44.
struct hkpPairCollisionFilter : hkReferencedObject, hkpCollidableCollidableFilter,
                                hkpShapeCollectionFilter, hkpRayShapeCollectionFilter,
                                hkpRayCollidableFilter
{
    unsigned int pad18[2];
    unsigned int m_type;
    unsigned int pad24[3];
    CB1BC0Map m_disabledPairs;
    hkpCollisionFilter* m_childFilter;

    explicit hkpPairCollisionFilter(hkpCollisionFilter*);
    ~hkpPairCollisionFilter() override;
    static void operator delete(void*);

    int disableCollisionsBetween(const hkpEntity*, const hkpEntity*);
    int enableCollisionsBetween(const hkpEntity*, const hkpEntity*);
    hkBool pairEnabled(const hkpEntity*, const hkpEntity*) const;
    hkBool IsCollisionEnabled(const hkpCollidable&, const hkpCollidable&) const override;
    hkBool IsCollisionEnabled(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                              const hkpShapeContainer&, hkpShapeKey) const override;
    hkBool IsCollisionEnabled(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                              const hkpShapeContainer&, const hkpShapeContainer&,
                              hkpShapeKey, hkpShapeKey) const override;
    int FilterAabb(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                   const hkpBvTreeShape*, hkAabb&, hkpShapeKey*, int) const override;
    hkBoolRet IsCollisionEnabled(const ShapeRayCastQuery&, const hkpShapeCollection&,
                                 const hkpShapeContainer&, hkpShapeKey) const override;
    hkBool IsCollisionEnabled(const WorldRayCastInput&, const hkpCollidable&) const override;
};
static_assert(sizeof(hkpPairCollisionFilter) == 0x40);
static_assert(offsetof(hkpPairCollisionFilter, m_type) == 0x20);
static_assert(offsetof(hkpPairCollisionFilter, m_disabledPairs) == 0x30);
static_assert(offsetof(hkpPairCollisionFilter, m_childFilter) == 0x3c);
