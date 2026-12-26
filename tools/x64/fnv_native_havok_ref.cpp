#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "fnv_native_allocator.h"
#include "fnv_native_havok_ref.h"
#include "hkClass.h"
#include "hkMemoryRouter.h"
#include "hkReferencedObjectLock.h"
#if defined(_M_IX86) && !defined(FNV_HAVOK_SMOKE)
#include "fnv_win32_hk_classes.h"
unsigned char* hkStatisticsCollectorUtil_hasContents(unsigned char*, const hkClass*);
void hkStatisticsCollectorUtil_addClassContentsAll(void*, const hkClass*, void*);
#endif

#include <atomic>
#include <algorithm>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace {
using Mode = hkReferencedObject::LockMode;

std::atomic<Mode> referenceMode{hkReferencedObject::LOCK_MODE_NONE};

CRITICAL_SECTION& Lock()
{
    static hkReferencedObjectLock earlyLock;
    auto* active = hkSingleton<hkReferencedObjectLock>::s_instance;
    return active ? active->m_kCriticalSection : earlyLock.m_kCriticalSection;
}

struct Guard {
    CRITICAL_SECTION* held;
    explicit Guard(bool take) : held(take ? &Lock() : nullptr) { if (held) EnterCriticalSection(held); }
    ~Guard() { if (held) LeaveCriticalSection(held); }
};

// Retail's hkDummySingleton factory (0x00CBB9C0) creates a referenced
// object with one extra virtual entry. That entry is the verified 0x00A29680.
class DummySingleton final : public hkReferencedObject {
public:
    virtual void Touch() {}
};

class SystemClock final : public hkReferencedObject {
public:
    virtual unsigned long long GetTickCounter()
    {
        LARGE_INTEGER value{};
        QueryPerformanceCounter(&value);
        return static_cast<unsigned long long>(value.QuadPart);
    }
    virtual unsigned long long GetTicksPerSecond()
    {
        LARGE_INTEGER frequency{};
        QueryPerformanceFrequency(&frequency);
        return static_cast<unsigned long long>(frequency.QuadPart);
    }
};
SystemClock* systemClock = nullptr;

// PC hkpUserShapePhantomTypeIdentifier stores a sequence of int enums.
// The matching constructor mislabels that array as hkArray<void*>.
class UserShapePhantomTypeIdentifier final : public hkReferencedObject {
public:
    std::vector<int> types;
};
UserShapePhantomTypeIdentifier* phantomTypeRegistry = nullptr;
}

// PC class-type fallback at 0x00C90350. The base only enumerates reflected
// content when given a class with declared members; native bootstrap
// services do not have reflected fields. Keep the actual collector call in
// the game build (the isolated smoke only uses those unreflected services).
const hkClass* hkReferencedObject::getClassType() const { return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector* out, const hkClass* cls) const
{
#if defined(_M_IX86) && !defined(FNV_HAVOK_SMOKE)
    // C90360 and CF6170 stop before the reference-tracking members,
    // even when they are inherited by an otherwise empty class.
    unsigned char hasMembers;
    if (cls && cls != &g_01268748 && *hkStatisticsCollectorUtil_hasContents(&hasMembers, cls))
        hkStatisticsCollectorUtil_addClassContentsAll(const_cast<hkReferencedObject*>(this), cls, out);
#else
    if (!out)
        return;
    for (auto* current = cls; current; current = current->m_parent) {
        if (current->m_declaredMembers.m_iElementCount > 0) {
#ifndef FNV_HAVOK_SMOKE
            extern void hkStatisticsCollectorUtil_addClassContentsAll(void*, const hkClass*, void*);
            hkStatisticsCollectorUtil_addClassContentsAll(const_cast<hkReferencedObject*>(this), cls, out);
#else
            throw std::logic_error("Reflection is not linked in the Havok base-system smoke");
#endif
            return;
        }
    }
#endif
}

void* FnvHavok::CreateWorldLock(unsigned spinCount)
{
    auto* lock = new CRITICAL_SECTION;
    if (!InitializeCriticalSectionAndSpinCount(lock, spinCount)) {
        delete lock;
        throw std::bad_alloc{};
    }
    return lock;
}

void FnvHavok::DestroyWorldLock(void* p) noexcept
{
    if (!p) return;
    auto* lock = static_cast<CRITICAL_SECTION*>(p);
    DeleteCriticalSection(lock);
    delete lock;
}

void* hkReferencedObject::operator new(std::size_t bytes)
{
    if (!bytes || bytes > MASK_MEMSIZE)
        throw std::bad_alloc{};
    void* object = hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(bytes));
    if (!object)
        throw std::bad_alloc{};
    // Several matching constructors preserve this flag field from allocation
    // time. Write its object representation without using an unbuilt vtable.
    const auto size = static_cast<unsigned short>(bytes);
    const auto* bytesOfSize = reinterpret_cast<const unsigned char*>(&size);
    auto* memory = static_cast<unsigned char*>(object);
    static_assert(sizeof(hkBaseObject) == sizeof(void*));
    memory[sizeof(hkBaseObject)] = bytesOfSize[0];
    memory[sizeof(hkBaseObject) + 1] = bytesOfSize[1];
    return object;
}

void hkReferencedObject::operator delete(void* object) { FnvMemory::Free(object); }
void hkReferencedObject::operator delete(void* object, std::size_t) { operator delete(object); }

void hkReferencedObject::addReferenceLockUnchecked() const
{
    if (m_memSizeAndFlags && m_referenceCount > 0 && m_referenceCount < (std::numeric_limits<short>::max)())
        ++m_referenceCount;
}

void hkReferencedObject::removeReferenceLockUnchecked() const
{
    if (m_memSizeAndFlags && m_referenceCount > 0 && --m_referenceCount == 0)
        delete this;
}

void hkReferencedObject::addReference() const
{
    if (!m_memSizeAndFlags)
        return;
    const Guard lock(getLockMode() == LOCK_MODE_AUTO);
    addReferenceLockUnchecked();
}

void hkReferencedObject::removeReference() const
{
    if (!m_memSizeAndFlags)
        return;
    bool destroy = false;
    {
        const Guard lock(getLockMode() == LOCK_MODE_AUTO);
        destroy = m_referenceCount > 0 && --m_referenceCount == 0;
    }
    if (destroy)
        delete this;
}

void hkReferencedObject::setLockMode(LockMode mode)
{
    if (mode < LOCK_MODE_NONE || mode > LOCK_MODE_MANUAL)
        throw std::invalid_argument("Invalid Havok reference lock mode");
    referenceMode.store(mode, std::memory_order_release);
}

hkReferencedObject::LockMode hkReferencedObject::getLockMode() { return referenceMode.load(std::memory_order_acquire); }
void hkReferencedObject::lockAll() { EnterCriticalSection(&Lock()); }
void hkReferencedObject::unlockAll() { LeaveCriticalSection(&Lock()); }
void hkReferencedObject::lockInit(LockMode mode) { setLockMode(mode); }

// Exact named retail helper entry points.
void hkReferencedObject_lockAll() { hkReferencedObject::lockAll(); }
void hkReferencedObject_unlockAll() { hkReferencedObject::unlockAll(); }
int hkReferencedObject_getLockMode() { return hkReferencedObject::getLockMode(); }
void hkReferencedObject_lockInit(int mode) { hkReferencedObject::lockInit(static_cast<Mode>(mode)); }
extern "C" void hkReferencedObject_setLockMode(int mode) { hkReferencedObject::setLockMode(static_cast<Mode>(mode)); }
void AddUnserializedReference(hkReferencedObject* object) { object->addReferenceLockUnchecked(); }
void ReleaseUnserializedReference(hkReferencedObject* object) { object->removeReferenceLockUnchecked(); }

template<> hkSingleton<hkReferencedObjectLock>::hkSingleton() = default;
hkReferencedObjectLock::hkReferencedObjectLock() throw()
    : m_multiThreaded(0), m_lLockCount(0), unk10(0), unk14(0)
{
    InitializeCriticalSection(&m_kCriticalSection);
}

hkReferencedObjectLock::~hkReferencedObjectLock() { DeleteCriticalSection(&m_kCriticalSection); }
void hkReferencedObjectLock::ReleaseReference() throw() { removeReference(); }

template<> hkReferencedObjectLock* hkSingleton<hkReferencedObjectLock>::s_instance = nullptr;
hkReferencedObject* FnvHavok::CreateReferencedObjectLock() { return Own(new hkReferencedObjectLock); }
void FnvHavok::PublishReferencedObjectLock(hkReferencedObject* instance) noexcept
{
    hkSingleton<hkReferencedObjectLock>::s_instance = static_cast<hkReferencedObjectLock*>(instance);
}
hkReferencedObject* FnvHavok::CreateDummySingleton() { return Own(new DummySingleton); }
hkReferencedObject* FnvHavok::CreateSystemClock() { return Own(new SystemClock); }
void FnvHavok::PublishSystemClock(hkReferencedObject* instance) noexcept { systemClock = static_cast<SystemClock*>(instance); }
unsigned long long hkStopwatch_getTickCounter()
{
    if (!systemClock)
        throw std::logic_error("Havok system clock is not initialized");
    return systemClock->GetTickCounter();
}
unsigned long long hkStopwatch_getTicksPerSecond()
{
    if (!systemClock)
        throw std::logic_error("Havok system clock is not initialized");
    return systemClock->GetTicksPerSecond();
}
hkReferencedObject* FnvHavok::CreateUserShapePhantomTypeIdentifier()
{
    return Own(new UserShapePhantomTypeIdentifier);
}
void FnvHavok::PublishUserShapePhantomTypeIdentifier(hkReferencedObject* instance) noexcept
{
    phantomTypeRegistry = static_cast<UserShapePhantomTypeIdentifier*>(instance);
}
void FnvHavok::RegisterShapePhantomType(int type)
{
    if (!phantomTypeRegistry)
        throw std::logic_error("Havok phantom types are not initialized");
    phantomTypeRegistry->types.push_back(type);
}
bool FnvHavok::HasShapePhantomType(int type)
{
    if (!phantomTypeRegistry)
        return false;
    const auto& types = phantomTypeRegistry->types;
    return std::find(types.begin(), types.end(), type) != types.end();
}
void FnvHavok::CallDummySingleton(hkReferencedObject& object) { static_cast<DummySingleton&>(object).Touch(); }
