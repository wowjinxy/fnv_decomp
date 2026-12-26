#pragma once
#include "hkpWorld.h"

// Keep the two queue operations private, as expected by other Win32 callers.
// Tests for blocked execution and queue counts are performed by the caller.
struct FnvContactWorldDispatch {
    static void operations(hkpWorld* world) { world->ExecutePendingOperations(); }
    static void bodies(hkpWorld* world) { world->ExecutePendingOperationQueues(); }
};
static_assert(offsetof(hkpWorld, m_pendingOperations) == 0x88);
static_assert(offsetof(hkpWorld, m_pendingOperationsCount) == 0x8c);
static_assert(offsetof(hkpWorld, m_pendingBodyOperationsCount) == 0x90);
