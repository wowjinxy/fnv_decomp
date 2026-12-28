#pragma once
#include "RecursiveSpinLock.h"
#include <stddef.h>

// 0040FBF0, with the same +0 owner / +4 depth used by its inline releases.
static_assert(offsetof(RecursiveSpinLock, m_uiOwningThreadID) == 0);
static_assert(offsetof(RecursiveSpinLock, m_uiRecursionCount) == 4);
static_assert(alignof(RecursiveSpinLock) == 32 && sizeof(RecursiveSpinLock) == 32);

// 011F42A0: one recursive lock even when a clone re-enters a downward pass.
extern RecursiveSpinLock g_scenePropertyLock;
