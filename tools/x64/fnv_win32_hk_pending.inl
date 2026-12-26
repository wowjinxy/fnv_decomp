#include "fnv_win32_hk_pending.h"

// Both queues live at +88h. Clear only this queue's count *before* the
// drain, since callbacks can enqueue further operations on the same world.
// @fnv 0x00c91120
void hkpWorld::ExecutePendingOperations()
{
    m_pendingOperationsCount = 0;
    static_cast<Pending*>(m_pendingOperations)->DrainPendingPhysicsOperations();
}

// @fnv 0x00c91140
void hkpWorld::ExecutePendingOperationQueues()
{
    m_pendingBodyOperationsCount = 0;
    static_cast<fnv_00cf7ae0::S_00cf7ae0*>(m_pendingOperations)
        ->hkpWorldOperationQueue_executeAllPendingBodyOperations();
}

// The constraint filter, simulation and world callback/operation units
// use the public spellings for the very same pair of PC targets.
void hkpWorld::FUN_00c91120() { ExecutePendingOperations(); }
void hkpWorld::UpdateFields_00c91140() { ExecutePendingOperationQueues(); }
