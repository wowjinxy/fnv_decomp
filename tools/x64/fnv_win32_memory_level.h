#pragma once
#include "fnv_win32_critical_section.h"

// 011DEFFC, constructed at FA3650 and destroyed at FD93A0.
class FnvMemoryLevelManager
{
public:
    unsigned threshold00, threshold04, lowBytes, threshold0C, lastFreeBytes;
    FnvWin32CriticalSection lock;

    FnvMemoryLevelManager();
    ~FnvMemoryLevelManager();
    bool WasLastCheckedMemLevelCloseToLow();
    void CheckMemoryLevel(bool inIdle);
};
static_assert(sizeof(FnvMemoryLevelManager) == 0x2c);
static_assert(offsetof(FnvMemoryLevelManager, lowBytes) == 8);
static_assert(offsetof(FnvMemoryLevelManager, lastFreeBytes) == 0x10);
static_assert(offsetof(FnvMemoryLevelManager, lock) == 0x14);

extern FnvMemoryLevelManager g_011deffc;
FnvMemoryLevelManager* __cdecl MemoryLevelManager_GetSingleton();
