#include "PathingPath.h"

// 008454F0 -> 0072BA80 (empty element cleanup) and 006A8500 (slot +8).
// Both route arrays hold trivial records with borrowed pointers. The virtual
// deallocator belongs to the original array; don't replace its vtable.
namespace {
template<class T> void ClearPathStorage(BSSimpleArray<T, 1024>& array)
{
    if (array.pBuffer)
    {
        array._Deallocate(array.pBuffer);
        array.pBuffer = nullptr;
        array.SimpleArrayStorage = 0;
        array.iSize = 0;
    }
}
}

// 006F4990 passes true twice, in the opposite order from destruction.
void PathingPath::TeleportPath_Clear()
{
    ClearPathStorage(Spaces);
    ClearPathStorage(Doors);
}
