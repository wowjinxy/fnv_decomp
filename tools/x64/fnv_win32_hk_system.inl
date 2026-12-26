// PC D065E0 / D06640 / D06C00. The allocator initializes the size word.
#include <cstring>
static_assert(sizeof(hkpPhysicsSystem) == 0x44);
static_assert(offsetof(hkpPhysicsSystem, m_rigidBodies) == 8);
static_assert(offsetof(hkpPhysicsSystem, m_constraints) == 0x14);
static_assert(offsetof(hkpPhysicsSystem, m_actions) == 0x20);
static_assert(offsetof(hkpPhysicsSystem, m_phantoms) == 0x2c);
static_assert(offsetof(hkpPhysicsSystem, m_name) == 0x38);
static_assert(offsetof(hkpPhysicsSystem, m_active) == 0x40);
static_assert(offsetof(hkpConstraintInstance, m_entities) == 0x14);

void* hkpPhysicsSystem::operator new(std::size_t n) { return hkReferencedObject::operator new(n); }

void hkpPhysicsSystem::operator delete(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(storage, bytes);
}

hkpPhysicsSystem::hkpPhysicsSystem() : m_userData(0), m_active(true) {}
hkpPhysicsSystem::hkpPhysicsSystem(FinishingFlag f)
    : hkReferencedObject(f), m_rigidBodies(f), m_constraints(f), m_actions(f),
      m_phantoms(f), m_name(f) {}
hkpPhysicsSystem::~hkpPhysicsSystem() throw() { removeAll(); }
hkBool hkpPhysicsSystem::hasContacts() const throw() { return hkBool(false); }

namespace {
template<class T> void releaseMembers(hkArray<T*>& entries)
{
    const int count = entries.GetLogicalSize();
    for (int i = 0; i < count; ++i)
        if (entries[i])
            reinterpret_cast<hkReferencedObject*>(entries[i])->removeReference();
    entries.m_iElementCount = 0;
}

template<class T> void insertMember(hkArray<T*>& entries, T* object)
{
    if (!object)
        return;
    reinterpret_cast<hkReferencedObject*>(object)->addReference();
    appendPhysicsArray<T*>(entries, object);
}

template<class T> void eraseMember(hkArray<T*>& entries, int index)
{
    reinterpret_cast<hkReferencedObject*>(entries[index])->removeReference();
    entries.removeAt(index);
}
}

// D06090: keep capacity and release in PC order, not member order.
void hkpPhysicsSystem::removeAll()
{
    releaseMembers(m_rigidBodies);
    releaseMembers(m_phantoms);
    releaseMembers(m_constraints);
    releaseMembers(m_actions);
}

void hkpPhysicsSystem::AddShape(hkpRigidBody* body) { insertMember(m_rigidBodies, body); }
void hkpPhysicsSystem::hkpPhysicsSystem_addPhantom(void* p) { insertMember(m_phantoms, static_cast<hkpPhantom*>(p)); }
void hkpPhysicsSystem::hkpPhysicsSystem_addConstraint(hkpConstraintInstance* c) { insertMember(m_constraints, c); }
void hkpPhysicsSystem::hkpPhysicsSystem_addAction(hkpAction* a) { insertMember(m_actions, a); }
void hkpPhysicsSystem::hkpPhysicsSystem_removeRigidBody(int i) { eraseMember(m_rigidBodies, i); }
void hkpPhysicsSystem::hkpPhysicsSystem_removePhantom(int i) { eraseMember(m_phantoms, i); }
void hkpPhysicsSystem::hkpPhysicsSystem_removeConstraint(int i) { eraseMember(m_constraints, i); }
void hkpPhysicsSystem::hkpPhysicsSystem_removeAction(int i) { eraseMember(m_actions, i); }

#include "fnv_win32_hk_system_clone.inl"
