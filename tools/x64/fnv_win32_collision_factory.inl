#include "NiCollisionData.h"
#include "fnv_native_allocator.h"
#include <new>

// EAD090: AA13E0 can return null. The native class allocator throws on
// exhaustion; use its underlying heap and only construct on success.
NiObject* __cdecl NiCollisionData_CreateObject()
{
    static_assert(sizeof(NiCollisionData) == 0x50);
    void* p = FnvMemory::Allocate(sizeof(NiCollisionData));
    if (!p)
        return nullptr;
    try {
        return ::new (p) NiCollisionData;
    } catch (...) {
        FnvMemory::Free(p);
        throw;
    }
}
