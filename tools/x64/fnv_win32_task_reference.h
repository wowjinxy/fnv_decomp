#pragma once

#include "fnv_x64.h"
#include "BSTask.h"

// PC 0044DD60: the lock-free map stores BSTask<__int64> and subclasses.
// Only the opaque task views in the matching Win32 routines cross this boundary.
namespace FnvTaskReference {
using Task = BSTask<__int64>;
static_assert(offsetof(Task, BackgroundTask) == 8);

inline void Retain(void* object)
{
    auto* task = static_cast<Task*>(object);
    _InterlockedIncrement(reinterpret_cast<volatile long*>(&task->BackgroundTask));
}

inline void Release(void* object)
{
    auto* task = static_cast<Task*>(object);
    if (!_InterlockedDecrement(reinterpret_cast<volatile long*>(&task->BackgroundTask)))
        delete task;
}
}
