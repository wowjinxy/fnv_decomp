#include "fnv_win32_hk_world_listeners.h"

static_assert(offsetof(hkpWorld, m_isLocked) == 0xbc);
static_assert(offsetof(hkpWorld, m_actionListeners) == 0x11c);
static_assert(offsetof(hkpWorld, m_entityListeners) == 0x128);
static_assert(offsetof(hkpWorld, m_phantomListeners) == 0x134);
static_assert(offsetof(hkpWorld, m_constraintListeners) == 0x140);
static_assert(offsetof(hkpWorld, m_worldDeletionListeners) == 0x14c);

// @fnv 0x00c91180
void hkpWorld::lock()
{
    hkReferencedObject::lockAll();
    ++m_isLocked;
}

// @fnv 0x00c91190
void hkpWorld::unlock()
{
    --m_isLocked;
    hkReferencedObject::unlockAll();
}

namespace FnvWorld {
// @fnv 0x00c937a0
void addActionListener(hkpWorld* w, void* p) { w->m_actionListeners.pushBack(p); }
// @fnv 0x00c937e0
void addConstraintListener(hkpWorld* w, void* p) { w->m_constraintListeners.pushBack(p); }
// @fnv 0x00c93820
void addEntityListener(hkpWorld* w, void* p) { w->m_entityListeners.pushBack(p); }
// @fnv 0x00c93860
void addPhantomListener(hkpWorld* w, void* p) { w->m_phantomListeners.pushBack(p); }

// Registration is a precondition. As in the PC routines, clear only the first
// slot and leave the size unchanged. Reverse dispatch compacts holes later.
static void clearListener(hkArray<void*>& entries, void* listener)
{
    entries.m_data[entries.indexOf(listener)] = nullptr;
}

// @fnv 0x00c91700
void removeActionListener(hkpWorld* w, void* p) { clearListener(w->m_actionListeners, p); }
// @fnv 0x00c91750
void removeConstraintListener(hkpWorld* w, void* p) { clearListener(w->m_constraintListeners, p); }
// @fnv 0x00c917a0
void removeEntityListener(hkpWorld* w, void* p) { clearListener(w->m_entityListeners, p); }
// @fnv 0x00c917f0
void removePhantomListener(hkpWorld* w, void* p) { clearListener(w->m_phantomListeners, p); }
// @fnv 0x00c91a70
void removeWorldDeletionListener(hkpWorld* w, void* p) { clearListener(w->m_worldDeletionListeners, p); }
}
