#include "fnv_win32_hk_lock.h"
#include "hkMemoryRouter.h"
#include <new>
#include <windows.h>

static_assert(sizeof(CRITICAL_SECTION) == sizeof(FnvHkLock) &&
              alignof(CRITICAL_SECTION) == alignof(FnvHkLock));

// @fnv 0x00cf6da0
FnvHkLock::FnvHkLock(unsigned spinCount) noexcept
{
    auto* cs = ::new (storage) CRITICAL_SECTION;
    InitializeCriticalSectionAndSpinCount(cs, spinCount);
}

void FnvHkLock::close() noexcept { DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(storage)); }
void FnvHkLock::enter() noexcept { EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(storage)); }
void FnvHkLock::leave() noexcept { LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(storage)); }

FnvHkLock* FnvHkLock::allocate(unsigned spinCount)
{
    void* p = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(FnvHkLock));
    return p ? ::new (p) FnvHkLock(spinCount) : nullptr;
}

void FnvHkLock::release()
{
    close();
    hkMemoryRouter::getInstance().heap().blockFree(this, sizeof(FnvHkLock));
}
