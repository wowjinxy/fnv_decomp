// Included only by the Win32 BSMain thread-safe structures unit. Each
// instantiation below has a PC vtable with the same nine key/count slots.
// The string-keyed Model map does not use these operations.
namespace FnvTaskMapKeys {
template<class Map>
constexpr bool CheckLayout()
{
    static_assert(sizeof(Map) == 0x40 && offsetof(Map, kLock) == 0x20);
    static_assert(offsetof(Map, m_ppDeletedNodeBuffers) == 4 && offsetof(Map, uiNumBuckets) == 8);
    static_assert(offsetof(Map, m_pBuckets) == 0xc && offsetof(Map, uiDeleteBatchSize) == 0x10);
    static_assert(offsetof(Map, pManager) == 0x14 && offsetof(Map, uiCount) == 0x18);
    static_assert(sizeof(typename Map::ThreadSafeHashTableNode) == 0xc);
    static_assert(sizeof(typename Map::DeletedNodeScanner) == 0x24);
    static_assert(sizeof(typename Map::Manager) == 0x10);
    return true;
}
}

// 0044CAA0 divides an unsigned address, 0044C1C0 uses the unsigned carry.
// 004534F0 returns without touching the borrowed key. 00665F10/0044CAC0
// copy that address, never the object. 0044BBC0/0044B730 use interlocked
// operations; 009611E0 is a plain read.
#define FNV_TASK_MAP_KEYS(Map, Key)                                            \
    static_assert(FnvTaskMapKeys::CheckLayout<Map>());                         \
    template<> unsigned Map::GetBucketForKey(Key key) {                        \
        return reinterpret_cast<unsigned>(key) % uiNumBuckets;                 \
    }                                                                          \
    template<> void Map::DeleteKey(Key) {}                                     \
    template<> Key Map::CopyKey(Key key) { return key; }                        \
    template<> void Map::CopyKeyDirect(Key key, Key& dest) { dest = key; }      \
    template<> bool Map::IsKeyGreaterOrEqual(Key a, Key b) const {             \
        return reinterpret_cast<unsigned>(a) >= reinterpret_cast<unsigned>(b); \
    }                                                                          \
    template<> bool Map::IsKeyEqual(Key a, Key b) const { return a == b; }     \
    template<> void Map::IncrementCount() {                                    \
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&uiCount));     \
    }                                                                          \
    template<> void Map::DecrementCount() {                                    \
        _InterlockedDecrement(reinterpret_cast<volatile long*>(&uiCount));     \
    }                                                                          \
    template<> unsigned Map::GetCount() const { return uiCount; }

using ReferenceTaskMap = LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference>>;
using IdleTaskMap = LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle>>;
using ReplacementTaskMap = LockFreeMap<Animation*, NiPointer<QueuedReplacementKFList>>;
using HelmetTaskMap = LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet>>;
FNV_TASK_MAP_KEYS(ReferenceTaskMap, TESObjectREFR*) // 0101747C
FNV_TASK_MAP_KEYS(IdleTaskMap, AnimIdle*)           // 010174CC
FNV_TASK_MAP_KEYS(ReplacementTaskMap, Animation*)   // 0101751C
FNV_TASK_MAP_KEYS(HelmetTaskMap, TESObjectREFR*)    // 0101756C
#undef FNV_TASK_MAP_KEYS
