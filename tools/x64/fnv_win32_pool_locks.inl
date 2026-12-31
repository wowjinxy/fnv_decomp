#include "fnv_win32_sync.h"
#include "BSThreadCriticalSectionPC.h"
#include <cstdlib>

// AA7030 and AA7370 have independent first-use flags and atexit
// callbacks. Neither owns the table of MemoryPool pointers.
namespace FnvPoolLocks {
static_assert(sizeof(BSThreadCriticalSectionPC) == 0x18);
static BSThreadCriticalSectionPC pageLock{};  // 011F6BB8
static unsigned pageFlags;                  // 011F6BD0
static BSThreadCriticalSectionPC checkLock{}; // 011F6BD4
static unsigned checkFlags;                 // 011F6BEC

// @fnv 0x00fdb2a0
static void __cdecl ReleasePageLock() { FnvSync::DeleteCriticalSection(&pageLock); }
// @fnv 0x00fdb2b0
static void __cdecl ReleaseCheckLock() { FnvSync::DeleteCriticalSection(&checkLock); }
}
