#pragma once
#include "fnv_image_reader_lock.h"

extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(_RTL_CRITICAL_SECTION*);

// Embedded Win32 critical section. Keep the SDK types opaque in the generated units.
class FnvWin32CriticalSection
{
    unsigned long words[6];
    _RTL_CRITICAL_SECTION* section() { return reinterpret_cast<_RTL_CRITICAL_SECTION*>(words); }
public:
    FnvWin32CriticalSection() { InitializeCriticalSection(section()); }
    ~FnvWin32CriticalSection() { DeleteCriticalSection(section()); }
    FnvWin32CriticalSection(const FnvWin32CriticalSection&) = delete;
    FnvWin32CriticalSection& operator=(const FnvWin32CriticalSection&) = delete;
    void Lock() { EnterCriticalSection(section()); }
    bool TryLock() { return TryEnterCriticalSection(section()) != 0; }
    void Unlock() { LeaveCriticalSection(section()); }
};
static_assert(sizeof(FnvWin32CriticalSection) == 0x18 && alignof(FnvWin32CriticalSection) == 4);
