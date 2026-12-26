#include "hkpBroadPhase.h"
#include "hkMemoryRouter.h"
#include <cstring>

// @fnv 0x00d97010
hkpBroadPhase::hkpBroadPhase() : m_lock(nullptr)
{
    m_kMultiThreadCheck.disable();
}

// @fnv 0x00d97050
void hkpBroadPhase::lockImplementation() throw() { m_lock->enter(); }

// @fnv 0x00d97060
void hkpBroadPhase::unlockImplementation() throw() { m_lock->leave(); }

// @fnv 0x00d97070
void hkpBroadPhase::enableMultiThreading(unsigned spinCount)
{
    if (!m_lock) {
        m_lock = FnvHkLock::allocate(spinCount);
        m_kMultiThreadCheck.reset(); // also executed when allocation failed
    }
}

// @fnv 0x00d970c0
hkpBroadPhase::~hkpBroadPhase()
{
    if (m_lock) {
        m_lock->release();
        m_lock = nullptr;
    }
}

// D97100 and D1A2D0: scalar deleting destructor reads the entire size
// word from storage after destruction; the allocator wrote it at +4.
void hkpBroadPhase::operator delete(void* p)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<unsigned char*>(p) + 4, sizeof bytes);
    hkMemoryRouter::getInstance().heap().blockFree(p, bytes);
}

// PC vtable 010D3F7C slot 13 points to A29680, a single ret.
void hkpBroadPhase::ClearBroadPhase() {}
