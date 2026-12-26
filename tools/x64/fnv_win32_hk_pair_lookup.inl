#include "fnv_win32_hk_pair.h"
#include "hkpLinkedCollidable.h"

static_assert(offsetof(hkpLinkedCollidable, m_collisionEntries) == 0x50);
static_assert(offsetof(hkpLinkedCollidable, m_collisionEntries.m_iElementCount) == 0x54);
static_assert(sizeof(hkpLinkedCollidable::CollisionKeyEntry) == 8);
static_assert(offsetof(hkpLinkedCollidable::CollisionKeyEntry, m_pCollidable) == 4);

// D081E0 returns the array itself, including size and capacity, not its buffer.
const hkArray<hkpLinkedCollidable::CollisionKeyEntry>&
hkpLinkedCollidable::getCollisionEntriesDeterministicUnchecked() const
{
    return reinterpret_cast<const hkArray<CollisionKeyEntry>&>(m_collisionEntries);
}
