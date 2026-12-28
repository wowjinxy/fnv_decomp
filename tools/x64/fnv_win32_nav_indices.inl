// PC 0106ABE4: unsigned 16-bit indices, not the signed ragdoll table.
#include "fnv_win32_trivial_array.h"
#include "BSSimpleArray.h"
#include <cstring>

using NavMeshU16Array = BSSimpleArray<unsigned short, 1024>;
static_assert(sizeof(NavMeshU16Array) == 16);
static_assert(offsetof(NavMeshU16Array, pBuffer) == 4 &&
              offsetof(NavMeshU16Array, iSize) == 8 &&
              offsetof(NavMeshU16Array, SimpleArrayStorage) == 12);

// @fnv 0x00691870
template<> unsigned short* NavMeshU16Array::_Allocate(unsigned count) {
    return static_cast<unsigned short*>(FormHeap_Allocate(count * sizeof(unsigned short)));
}
// PC 006DB090 -> 00401030.
template<> void NavMeshU16Array::_Deallocate(unsigned short* items) {
    FormHeapFreeAndLog_00401030(items);
}
// @fnv 0x006918a0
template<> unsigned short* NavMeshU16Array::_Reallocate(unsigned short* items, unsigned count) {
    return static_cast<unsigned short*>(Reallocate(items, count * sizeof(unsigned short)));
}

// @fnv 0x00692290
template<> void NavMeshU16Array::_InitialSetup(unsigned capacity, unsigned initialSize) {
    pBuffer = nullptr;
    iSize = SimpleArrayStorage = 0;
    if (capacity < initialSize)
        capacity = initialSize;
    if (capacity) {
        pBuffer = _Allocate(capacity);
        SimpleArrayStorage = capacity;
    }
    if (initialSize) {
        InitializeItems(pBuffer, initialSize);
        iSize = initialSize;
    }
}

// @fnv 0x006917d0
template<> NavMeshU16Array::BSSimpleArray() {
    _InitialSetup(0, 0);
}

// 0072BA80 iterates trivial elements without touching their storage.
template<> void NavMeshU16Array::ReleaseElements(unsigned short* items, unsigned count) {
    using Index = unsigned short;
    for (unsigned i = 0; i < count; ++i)
        items[i].~Index();
}

// 008454F0 -> 0072BA80, 006A8500. A null buffer leaves both counts alone.
template<> void NavMeshU16Array::Clear(bool freeStorage) {
    if (!pBuffer) return;
    ReleaseElements(pBuffer, iSize);
    if (freeStorage) {
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = 0;
    }
    iSize = 0;
}

// 005EF6A0 only resizes the existing allocation if every slot is preserved.
// 005EFDD0 moves two bytes per element; SetSize publishes the new count.
template<> void NavMeshU16Array::ReallocateStorage(unsigned requested, unsigned preserve) {
    if (!pBuffer) {
        pBuffer = _Allocate(requested);
        SimpleArrayStorage = requested;
    } else if (preserve == SimpleArrayStorage) {
        pBuffer = _Reallocate(pBuffer, requested);
    } else {
        auto* next = _Allocate(requested);
        if (preserve)
            std::memmove(next, pBuffer, preserve * sizeof(*next));
        _Deallocate(pBuffer);
        pBuffer = next;
    }
}
