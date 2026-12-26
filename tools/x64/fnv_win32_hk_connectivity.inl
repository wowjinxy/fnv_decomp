#include "fnv_win32_hk_union_find.h"
#include "fnv_win32_hk_byte_array.inl"
#include "hkpSimulationIsland.h"
#include "hkpEntity.h"
#include "hkpAction.h"

namespace FnvConnectivity {
struct Constraint {
    hkpConstraintInstance* instance;
    hkpEntity* bodies[2];
    unsigned char rest[0x24];
};
using Key = hkpLinkedCollidable::CollisionKeyEntry;
static_assert(sizeof(Constraint) == 0x30 && offsetof(Constraint, bodies) == 4);
static_assert(sizeof(Key) == 8 && offsetof(Key, m_pCollidable) == 4);
static_assert(offsetof(hkpSimulationIsland, entities) == 0x48 && offsetof(hkpSimulationIsland, actions) == 0x38);
static_assert(offsetof(hkpEntity, m_kCollidable.m_collisionEntries) == 0x60);
static_assert(offsetof(hkpLinkedCollidable, m_ownerOffset) == 0x10);
static_assert(offsetof(hkpEntity, m_storageIndex) == 0xa8);
static_assert(offsetof(hkpEntity, m_constraintsMaster.m_data) == 0xac);
static_assert(offsetof(hkpEntity, m_constraintsMaster.m_iElementCount) == 0xb0);
static_assert(offsetof(hkpEntity, m_motion.m_type) == 0xe8 && hkpMotion::MOTION_FIXED == 5);

static bool fixed(const hkpEntity* body)
{
    return body->m_motion.m_type.m_storage == hkpMotion::MOTION_FIXED;
}
}

// @fnv 0x00d074c0
bool hkpSimulationIsland::isFullyConnected(hkUnionFind& groups)
{
    using namespace FnvConnectivity;
    for (int e = 0; e < entities.count; ++e) {
        const auto& entries = entities.data[e]->m_kCollidable.m_collisionEntries;
        auto* keys = reinterpret_cast<const Key*>(entries.m_data);
        for (int i = 0; i < entries.getSize(); ++i) {
            auto* col = keys[i].m_pCollidable;
            auto* other = reinterpret_cast<hkpEntity*>(reinterpret_cast<char*>(col) + col->m_ownerOffset);
            if (fixed(other)) continue;
            groups.Union(e, other->m_storageIndex);
            if (groups.isOneGroup()) return true;
        }
    }
    for (int e = 0; e < entities.count; ++e) {
        const auto& master = entities.data[e]->m_constraintsMaster;
        auto* constraints = static_cast<const Constraint*>(master.m_data);
        for (int i = 0; i < master.m_iElementCount; ++i) {
            auto& pair = constraints[i].bodies;
            if (fixed(pair[0]) || fixed(pair[1])) continue;
            groups.Union(pair[0]->m_storageIndex, pair[1]->m_storageIndex);
            if (groups.isOneGroup()) return true;
        }
    }
    hkInplaceArray<hkpEntity*, 10> members;
    for (int i = 0; i < actions.count; ++i) {
        auto* action = actions.data[i];
        if (!action) continue;
        members.m_iElementCount = 0;
        action->GetEntities(members);
        hkpEntity* first = nullptr;
        for (int j = 0; j < members.getSize(); ++j) {
            auto* body = members[j];
            if (fixed(body)) continue;
            if (!first) {
                first = body;
            } else {
                groups.Union(first->m_storageIndex, body->m_storageIndex);
                if (groups.isOneGroup()) return true;
            }
        }
    }
    return groups.isOneGroup();
}

// @fnv 0x00d077d0
bool hkpSimulationIsland::isFullyConnected()
{
    auto* storage = static_cast<int*>(hkMemoryRouter::getInstance().m_stack.m_next.val());
    const unsigned bytes = (entities.count * sizeof(int) + 127u) & ~127u;
    hkMemoryRouter::getInstance().m_stack.m_next = reinterpret_cast<char*>(storage) + bytes;
    hkUnionFind groups(&storage, entities.count);
    const bool result = isFullyConnected(groups);
    hkMemoryRouter::getInstance().m_stack.m_next = storage;
    return result;
}
