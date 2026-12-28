// Concrete entry points for the four one-word pointer key and owning task
// maps instantiated by BSMain. Map::Lookup holds the lock; LookupUnlocked
// deliberately does not. Pass the original output slot even on a miss.
#include "LockFreeMap.h"
#include "NiPointer.h"

class TESObjectREFR;
class AnimIdle;
class Animation;
class QueuedReference;
class QueuedAnimIdle;
class QueuedReplacementKFList;
class QueuedHelmet;

#define FNV_TASK_MAP_LOOKUP(Key, Value)                                         \
    static_assert(sizeof(NiPointer<Value>) == sizeof(FnvTaskMap::Ptr));          \
    static_assert(offsetof(NiPointer<Value>, m_pObject) == 0);                   \
    template<> void* LockFreeMap<Key, NiPointer<Value>>::AllocateInterface(      \
        unsigned index) {                                                       \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->AllocateWorker(index);  \
    }                                                                           \
    template<> bool LockFreeMap<Key, NiPointer<Value>>::GetAt(                  \
        Key key, NiPointer<Value>& out) {                                        \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->Lookup(                 \
            reinterpret_cast<unsigned>(key), reinterpret_cast<FnvTaskMap::Ptr&>(out)); \
    }                                                                           \
    template<> bool LockFreeMap<Key, NiPointer<Value>>::SetAt(                  \
        unsigned index, Key key, const NiPointer<Value>& value, bool replace) {  \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->InsertAtBucket(         \
            index, reinterpret_cast<unsigned>(key),                             \
            reinterpret_cast<const FnvTaskMap::Ptr&>(value), replace);           \
    }                                                                           \
    template<> bool LockFreeMap<Key, NiPointer<Value>>::SetAtAlt(               \
        Key key, const NiPointer<Value>& value, bool replace) {                  \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->Insert(                 \
            reinterpret_cast<unsigned>(key),                                    \
            reinterpret_cast<const FnvTaskMap::Ptr&>(value), replace);           \
    }                                                                           \
    template<> bool LockFreeMap<Key, NiPointer<Value>>::RemoveAt(Key key) {     \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->RemoveKey(              \
            reinterpret_cast<unsigned>(key));                                   \
    }                                                                           \
    template<> bool LockFreeMap<Key, NiPointer<Value>>::GetAtAlt(               \
        Key key, NiPointer<Value>& out) {                                        \
        return reinterpret_cast<FnvTaskMap::Map*>(this)->LookupUnlocked(         \
            reinterpret_cast<unsigned>(key), reinterpret_cast<FnvTaskMap::Ptr&>(out)); \
    }

FNV_TASK_MAP_LOOKUP(TESObjectREFR*, QueuedReference)
FNV_TASK_MAP_LOOKUP(AnimIdle*, QueuedAnimIdle)
FNV_TASK_MAP_LOOKUP(Animation*, QueuedReplacementKFList)
FNV_TASK_MAP_LOOKUP(TESObjectREFR*, QueuedHelmet)
#undef FNV_TASK_MAP_LOOKUP
