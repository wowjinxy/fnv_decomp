#pragma once
#include "fnv_win32_critical_section.h"

// 011D5A9C is separate from the memory-level manager's own lock.
extern FnvWin32CriticalSection g_011d5a9c;
extern int DAT_011d59dc;
int __cdecl BSFaceGenModelMap_GetFaceGenLockCount();
void BSFaceGenManager_LockFaceGenAccess();
bool BSFaceGenManager_TryLockFaceGenAccess();
void BSFaceGenManager_UnlockFaceGenAccess();
