#include "fnv_win32_pair_filter.h"
#include "hkMemoryRouter.h"
#include "hkpCollidable.h"
#include "hkpCollisionFilter.h"

static_assert(offsetof(hkpCollidable, m_ownerOffset) == 0x10);
static_assert(offsetof(hkpCollidable, m_broadPhaseHandle) +
              offsetof(hkpTypedBroadPhaseHandle, m_type) == 0x18);

// DEF2B0, DEF1E0 and DEF3D0 sign extend the 32-bit IDs before sorting
// unsigned. Addition, not bitwise OR, preserves the high word carry.
static CB1BC0Key PairKey(const hkpEntity* first, const hkpEntity* second)
{
    CB1BC0Key a = static_cast<CB1BC0Key>(reinterpret_cast<int>(first));
    CB1BC0Key b = static_cast<CB1BC0Key>(reinterpret_cast<int>(second));
    return a < b ? (a << 32) + b : (b << 32) + a;
}

// @fnv 0x00def350
hkpPairCollisionFilter::hkpPairCollisionFilter(hkpCollisionFilter* child)
    : m_type(0), m_disabledPairs{nullptr, 0, -1}
{
    m_disabledPairs.ResizeToFit(hkMemoryRouter::getInstance().heap(), 0);
    m_childFilter = child;
    m_type = 5;
    if (child)
        child->addReference();
}

// @fnv 0x00def160
hkpPairCollisionFilter::~hkpPairCollisionFilter()
{
    if (m_childFilter)
        m_childFilter->removeReference();
    m_disabledPairs.ClearAndDeallocate(hkMemoryRouter::getInstance().heap());
}

// 00DEF4C0/4D0/4E0/4F0: MSVC emits the four secondary deleting
// destructors, all forwarding to the primary 00DEF500.
void hkpPairCollisionFilter::operator delete(void* memory)
{
    const auto* data = static_cast<const unsigned char*>(memory);
    hkMemoryRouter::getInstance().heap().blockFree(memory, data[4] | (data[5] << 8));
}

// @fnv 0x00def2b0
int hkpPairCollisionFilter::disableCollisionsBetween(const hkpEntity* a, const hkpEntity* b)
{
    const auto key = PairKey(a, b);
    const auto count = m_disabledPairs.FindValueForKey(key, 0) + 1;
    m_disabledPairs.InsertKeyValue(hkMemoryRouter::getInstance().heap(), key, count);
    return static_cast<int>(count);
}

// @fnv 0x00def1e0
int hkpPairCollisionFilter::enableCollisionsBetween(const hkpEntity* a, const hkpEntity* b)
{
    const auto key = PairKey(a, b);
    auto count = m_disabledPairs.FindValueForKey(key, 0);
    if (!count)
        return 0;
    if (--count)
        m_disabledPairs.InsertKeyValue(hkMemoryRouter::getInstance().heap(), key, count);
    else
        m_disabledPairs.RemoveKey(key);
    return static_cast<int>(count);
}

// @fnv 0x00def3d0
hkBool hkpPairCollisionFilter::pairEnabled(const hkpEntity* a, const hkpEntity* b) const
{
    return !a || !b || m_disabledPairs.FindKey(PairKey(a, b)) > m_disabledPairs.m_iPairCount;
}

static const hkpEntity* PairEntity(const hkpCollidable& body)
{
    return body.m_broadPhaseHandle.m_type == 1
        ? reinterpret_cast<const hkpEntity*>(reinterpret_cast<const char*>(&body) + body.m_ownerOffset)
        : nullptr;
}

// @fnv 0x00def450
hkBool hkpPairCollisionFilter::IsCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const
{
    const hkpCollidableCollidableFilter* filter = m_childFilter;
    if (filter && !filter->IsCollisionEnabled(a, b))
        return false;
    return pairEnabled(PairEntity(a), PairEntity(b));
}

// @fnv 0x00def070
hkBool hkpPairCollisionFilter::IsCollisionEnabled(const CollisionAgentContext& input, const hkpCdBody& a,
    const hkpCdBody& b, const hkpShapeContainer& ca, const hkpShapeContainer& cb,
    hkpShapeKey ka, hkpShapeKey kb) const
{
    return !m_childFilter || m_childFilter->IsCollisionEnabled(input, a, b, ca, cb, ka, kb);
}

// @fnv 0x00def020
hkBool hkpPairCollisionFilter::IsCollisionEnabled(const CollisionAgentContext& input, const hkpCdBody& a,
    const hkpCdBody& b, const hkpShapeContainer& cb, hkpShapeKey kb) const
{
    return !m_childFilter || m_childFilter->IsCollisionEnabled(input, a, b, cb, kb);
}

// @fnv 0x00cbfb90
int hkpPairCollisionFilter::FilterAabb(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
    const hkpBvTreeShape*, hkAabb&, hkpShapeKey*, int capacity) const
{
    return capacity;
}

// @fnv 0x00def0d0
hkBoolRet hkpPairCollisionFilter::IsCollisionEnabled(const ShapeRayCastQuery& input,
    const hkpShapeCollection& shapes, const hkpShapeContainer& container, hkpShapeKey key) const
{
    const hkpRayShapeCollectionFilter* filter = m_childFilter;
    return !filter || filter->IsCollisionEnabled(input, shapes, container, key).m_cBooleanValue;
}

// @fnv 0x00def120
hkBool hkpPairCollisionFilter::IsCollisionEnabled(const WorldRayCastInput& input, const hkpCollidable& target) const
{
    const hkpRayCollidableFilter* filter = m_childFilter;
    return !filter || filter->IsCollisionEnabled(input, target);
}
