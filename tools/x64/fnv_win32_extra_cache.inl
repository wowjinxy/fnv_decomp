// PC 011C38E4 and the extra-list fields of the per-thread block.
// The lock is also used by legacy callers in ExtraDataList.obj.
#include "RecursiveSpinLock.h"
#include "BaseExtraList.h"
#include "BSExtraData.h"
#include <atomic>
#include <cstring>

extern RecursiveSpinLock g_011c3920;

namespace {
struct ExtraListGuard {
    explicit ExtraListGuard(const char* name = nullptr) { g_011c3920.Lock(name); }
    ~ExtraListGuard() { g_011c3920.Unlock(); }
    ExtraListGuard(const ExtraListGuard&) = delete;
    ExtraListGuard& operator=(const ExtraListGuard&) = delete;
};

struct ExtraListCache {
    unsigned reserved[2];
    const BaseExtraList* list;
    unsigned stamp;
    BSExtraData* entries[0x93];
};
static_assert(offsetof(ExtraListCache, list) == 8 && offsetof(ExtraListCache, stamp) == 12);
static_assert(offsetof(ExtraListCache, entries) == 16 && sizeof(ExtraListCache::entries) == 0x24c);
static_assert(offsetof(BaseExtraList, pHead) == 4 && offsetof(BaseExtraList, iFlags) == 8);
static_assert(offsetof(BSExtraData, cEtype) == 4 && offsetof(BSExtraData, pNext) == 8);

__declspec(thread) ExtraListCache extraCache;
std::atomic<unsigned> extraStamp{0};
static_assert(sizeof(extraStamp) == 4);

void AdvanceExtraStamp()
{
    // Writers hold the recursive list lock. A stale thread must stay stale
    // until its next lookup, so increment its stamp rather than copying.
    extraStamp.fetch_add(1, std::memory_order_relaxed);
    ++extraCache.stamp;
}
}

// @fnv 0x0040f7d0
void __cdecl BaseExtraList_ClearLastExtra(void* list, int type)
{
    AdvanceExtraStamp();
    if (list == extraCache.list && static_cast<unsigned>(type) < 0x93)
        extraCache.entries[type] = nullptr;
}

// @fnv 0x0040f860
void __cdecl BaseExtraList_ClearLastExtraAll(const BaseExtraList* list)
{
    AdvanceExtraStamp();
    if (list == extraCache.list)
    {
        std::memset(extraCache.entries, 0, sizeof extraCache.entries);
        extraCache.list = nullptr;
    }
}

// @fnv 0x0040f900
void ResetTlsBufferIfStale()
{
    const auto stamp = extraStamp.load(std::memory_order_relaxed);
    if (extraCache.stamp != stamp)
    {
        extraCache.list = nullptr;
        std::memset(extraCache.entries, 0, sizeof extraCache.entries);
        extraCache.stamp = stamp;
    }
}

// @fnv 0x0040f9e0
BSExtraData* __cdecl BaseExtraList_GetLastExtra(const BaseExtraList* list, int type)
{
    if (list != extraCache.list)
        return nullptr;
    ResetTlsBufferIfStale();
    return static_cast<unsigned>(type) < 0x93 ? extraCache.entries[type] : nullptr;
}

// @fnv 0x0040fa40
void __cdecl BaseExtraList_SetLastExtra(const BaseExtraList* list, BSExtraData* extra)
{
    if (!list || !extra)
        return;
    if (list != extraCache.list)
    {
        std::memset(extraCache.entries, 0, sizeof extraCache.entries);
        extraCache.list = list;
    }
    if (extra->cEtype < 0x93)
        extraCache.entries[extra->cEtype] = extra;
}
