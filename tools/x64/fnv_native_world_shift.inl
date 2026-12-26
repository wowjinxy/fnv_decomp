// PC 00c96a20. Shift the broad phase, propagate the effective movement and
// rebuild only the bounds of shaped entities. The pairs carry two pointers.
#include "fnv_world_border.h"
#include "hkpBroadPhase.h"
#include "hkpAabbPhantom.h"
#include "hkpShapePhantom.h"
#include "hkpCollisionInput.h"
#include "hkpTypedBroadPhaseHandle.h"
#include "fnv_world_input.h"
#include "hkpCollisionDispatcher.h"
#include "hkpAgentNnEntry.h"

void hkpWorldAgentUtil_addAgent(hkpCollidable*, hkpCollidable*, FnvWorld::ProcessInput*);
#ifdef _M_IX86
#include "fnv_win32_hk_pair.h"
#else
hkpAgentNnEntry* FindEntryValue(const hkpCollidable*, const hkpCollidable*);
void hkpWorldAgentUtil_removeAgent(hkpAgentNnEntry*);
#endif

static_assert(sizeof(BroadPhaseCastCollector) == 2 * sizeof(void*));

namespace {
struct PairListener
{
    virtual ~PairListener() = default;
    virtual void Add(BroadPhaseCastCollector&) = 0;
    virtual void Remove(BroadPhaseCastCollector&) = 0;
    static hkpTypedBroadPhaseHandle& Handle(hkpBroadPhaseHandle* p)
    {
        return *reinterpret_cast<hkpTypedBroadPhaseHandle*>(p);
    }
    static hkpCollidable* Owner(const hkpTypedBroadPhaseHandle& h)
    {
        return reinterpret_cast<hkpCollidable*>(reinterpret_cast<char*>(
            const_cast<hkpTypedBroadPhaseHandle*>(&h)) + h.m_ownerOffset);
    }
};

// The unregistered pair handler in the PC vtable is 00d87bd0/00d87be0.
struct IgnoredPair final : hkReferencedObject, PairListener
{
    void Add(BroadPhaseCastCollector&) override {}
    void Remove(BroadPhaseCastCollector&) override {}
};

// 00cf6de0/00cf6e40 and 00cf6ea0/00cf6f10. Two phantoms each receive
// notification. Two world borders are deliberately ignored.
template<int Type>
struct WorldOverlapPair final : hkReferencedObject, PairListener
{
    void Change(BroadPhaseCastCollector& pair, bool add)
    {
        auto& a = Handle(pair.m_kPointA);
        auto& b = Handle(pair.m_kPointB);
        if (Type == 3 && a.m_type == 3 && b.m_type == 3) return;
        auto notify = [add](auto& self, auto& other) {
            if (self.m_type != Type) return;
            auto* owner = Owner(self);
            auto* phantom = reinterpret_cast<hkpPhantom*>(reinterpret_cast<char*>(owner) + owner->m_ownerOffset);
            auto* target = reinterpret_cast<OverlapCollidable*>(Owner(other));
            if (add) phantom->add(target);
            else phantom->remove(target);
        };
        notify(a, b);
        notify(b, a);
    }
    void Add(BroadPhaseCastCollector& pair) override { Change(pair, true); }
    void Remove(BroadPhaseCastCollector& pair) override { Change(pair, false); }
};

// 00d10800/00d10860. +14 is a prediction flag, not an address.
struct EntityPair final : hkReferencedObject, PairListener
{
    explicit EntityPair(hkpWorld& w) : world(w) {}
    hkpWorld& world;
    void Add(BroadPhaseCastCollector& pair) override
    {
        auto& a = Handle(pair.m_kPointA);
        auto& b = Handle(pair.m_kPointB);
        auto* input = static_cast<FnvWorld::ProcessInput*>(world.m_collisionInput);
        auto* dispatcher = input->m_dispatcher.val();
        if (unsigned(a.m_objectQualityType) >= 10 || unsigned(b.m_objectQualityType) >= 10)
            throw std::out_of_range("unassigned collision quality");
        const int index = dispatcher->m_aucByteGrid[a.m_objectQualityType][b.m_objectQualityType];
        if (!index) return;
        input->m_createPredictiveAgents = dispatcher->m_pCollisionQualityInfo[index].m_useContinuousPhysics.val();
        hkpWorldAgentUtil_addAgent(Owner(a), Owner(b), input);
    }
    void Remove(BroadPhaseCastCollector& pair) override
    {
#ifdef _M_IX86
        auto* agent = FindEntryValue(static_cast<hkpLinkedCollidable*>(Owner(Handle(pair.m_kPointA))),
                                     static_cast<hkpLinkedCollidable*>(Owner(Handle(pair.m_kPointB))));
#else
        auto* agent = FindEntryValue(Owner(Handle(pair.m_kPointA)), Owner(Handle(pair.m_kPointB)));
#endif
        if (agent) hkpWorldAgentUtil_removeAgent(agent);
    }
};
struct PairTable
{
    PairListener* listeners[8][8];
    IgnoredPair ignored;
    PairTable()
    {
        for (auto& row : listeners)
            for (auto& entry : row) entry = &ignored;
    }
    void Install(PairListener& entity, PairListener& phantom, PairListener& border)
    {
        listeners[1][1] = &entity;
        listeners[1][2] = listeners[2][1] = listeners[2][2] = &phantom;
        listeners[1][3] = listeners[3][1] = listeners[2][3] = listeners[3][2] = listeners[3][3] = &border;
    }

    // 00cf7080. Use signed owner displacements and let C++ select the
    // collidable-filter base rather than adding a fixed eight bytes.
    void Add(BroadPhaseCastCollector& pair, const hkpCollidableCollidableFilter& filter)
    {
        auto& a = PairListener::Handle(pair.m_kPointA);
        auto& b = PairListener::Handle(pair.m_kPointB);
        if (unsigned(a.m_type) >= 8 || unsigned(b.m_type) >= 8)
            throw std::out_of_range("invalid broad-phase handle");
        if (filter.IsCollisionEnabled(*PairListener::Owner(a), *PairListener::Owner(b)))
            listeners[a.m_type][b.m_type]->Add(pair);
    }
};

void ShiftBorder(bpb::hkpBroadPhaseBorder& border, const hkVector4& shift)
{
    for (auto* phantom : border.m_kPhantoms)
    {
        switch (phantom->getType())
        {
        case 0:
        {
            auto& box = static_cast<hkpAabbPhantom*>(phantom)->m_aabb;
            box.m_kMinimumCorner.quad = _mm_add_ps(box.m_kMinimumCorner.quad, shift.quad);
            box.m_kMaximumCorner.quad = _mm_add_ps(box.m_kMaximumCorner.quad, shift.quad);
            break;
        }
        case 1:
        case 2:
        {
            auto& pos = static_cast<hkpShapePhantom*>(phantom)->m_motionState.m_transform.m_vTranslation;
            pos = _mm_add_ps(pos, shift.quad);
            break;
        }
        }
    }
}
} // namespace

void hkpEntityAabbUtil_entityBatchRecalcAabb(void*, hkpEntity**, int);

void hkpWorld::shiftBroadPhase(const hkVector4& distance, hkVector4& effective, int update)
{
    auto* broad = static_cast<hkpBroadPhase*>(m_broadPhase);
    hkArray<BroadPhaseCastCollector> pairs;
    broad->ShiftBroadPhase(distance, effective, pairs);
    auto& info = static_cast<hkpCollisionInput*>(m_collisionInput)->m_aabb32Info;
    hkVector4 low, high;
    broad->GetOffsetLowHigh32Bit(low, high);
    info.m_kAabbMin.m_vComponents = low.quad;
    info.m_kAabbMaximum.m_vComponents = high.quad;
    for (auto& extent : m_broadPhaseExtents)
        extent.quad = _mm_add_ps(extent.quad, effective.quad);

    lockCriticalOperations();
    struct Unlock {
        hkpWorld& world;
        ~Unlock() { world.unlockAndAttemptToExecutePendingOperations(); }
    } unlock{*this};
    auto* table = static_cast<PairTable*>(m_broadPhaseDispatcher);
    for (int i = 0; i < pairs.m_iElementCount; ++i)
        table->Add(pairs.m_data[i], *static_cast<hkpCollisionFilter*>(m_collisionFilter));
    if (m_broadPhaseBorder)
        ShiftBorder(*static_cast<bpb::hkpBroadPhaseBorder*>(m_broadPhaseBorder), effective);
    if (update == SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS)
    {
        hkArray<hkpEntity*> entities;
        auto& heap = hkMemoryRouter::getInstance().heap();
        auto collect = [&](void* entry) {
            auto& list = static_cast<hkpSimulationIsland*>(entry)->entities;
            for (int j = 0; j < list.count; ++j)
                if (list.data[j]->m_kCollidable.m_pCollisionShape)
                    entities._pushBack(heap, list.data[j]);
        };
        if (m_fixedIsland)
            collect(m_fixedIsland);
        for (int i = 0; i < m_activeSimulationIslands.m_iElementCount; ++i)
            collect(m_activeSimulationIslands.m_data[i]);
        for (int i = 0; i < m_inactiveSimulationIslands.m_iElementCount; ++i)
            collect(m_inactiveSimulationIslands.m_data[i]);
        hkpEntityAabbUtil_entityBatchRecalcAabb(m_collisionInput, entities.m_data, entities.m_iElementCount);
    }
}
