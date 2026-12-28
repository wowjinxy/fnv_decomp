#pragma once
#include "fnv_image_reader_lock.h"

// PC 011D5CC0, constructed and destroyed in the original CRT table.
class FnvTreeLock
{
    unsigned long storage[6];
    _RTL_CRITICAL_SECTION* section() { return reinterpret_cast<_RTL_CRITICAL_SECTION*>(storage); }
public:
    FnvTreeLock() { InitializeCriticalSection(section()); }
    ~FnvTreeLock() { DeleteCriticalSection(section()); }
    void Enter() { EnterCriticalSection(section()); }
    void Leave() { LeaveCriticalSection(section()); }
    FnvTreeLock(const FnvTreeLock&) = delete;
    FnvTreeLock& operator=(const FnvTreeLock&) = delete;
};
static_assert(sizeof(FnvTreeLock) == 0x18 && alignof(FnvTreeLock) == 4, "Win32 tree lock");
extern FnvTreeLock g_011d5cc0;
