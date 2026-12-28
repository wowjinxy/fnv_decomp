#pragma once
#include "RecursiveSpinLock.h"
#include <stddef.h>

// 0040FBF0, with the same +0 owner / +4 depth used by its inline releases.
struct FUN_0040fbf0_shell : public RecursiveSpinLock
{
    void BSSpinLock_Lock(char*);
};
static_assert(offsetof(FUN_0040fbf0_shell, m_uiOwningThreadID) == 0);
static_assert(offsetof(FUN_0040fbf0_shell, m_uiRecursionCount) == 4);
static_assert(alignof(FUN_0040fbf0_shell) == 32 && sizeof(FUN_0040fbf0_shell) == 32);

// 011F42A0: one recursive lock even when a clone re-enters a downward pass.
extern FUN_0040fbf0_shell g_scenePropertyLock;
