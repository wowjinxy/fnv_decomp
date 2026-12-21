#pragma once

#include <windows.h>

// Shared by both media channels. This is not either worker's submission lock.
class FalloutMediaLock
{
public:
    FalloutMediaLock() { InitializeCriticalSection(&section); }
    ~FalloutMediaLock() { DeleteCriticalSection(&section); }
    FalloutMediaLock(const FalloutMediaLock&) = delete;
    FalloutMediaLock& operator=(const FalloutMediaLock&) = delete;

    // 004538A0 forwards the argument; 004538E0 never inspects it.
    void Enter(int) { EnterCriticalSection(&section); }
    void Leave() { LeaveCriticalSection(&section); }

    CRITICAL_SECTION section;
};

static_assert(sizeof(void*) != 4 || sizeof(FalloutMediaLock) == 0x18, "Win32 media lock");
extern FalloutMediaLock g_011dd3d8;
