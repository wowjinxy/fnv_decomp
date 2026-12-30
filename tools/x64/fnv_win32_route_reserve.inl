#include "fnv_win32_route.h"
#include <cstring>

namespace {
// 006DC590 / 009F6540: only a full buffer can go through slot +0xC.
// Otherwise copy just the retained records, then release the old storage.
template<class T>
void ReserveRoute(BSSimpleArray<T, 1024>& array, unsigned count)
{
    if (count == array.SimpleArrayStorage)
        return;
    // 0072BA80 does no work for these two trivial record types.
    if (count < array.iSize)
        array.iSize = count;

    T* old = array.pBuffer;
    if (!old)
        array.pBuffer = array._Allocate(count);
    else if (array.iSize == array.SimpleArrayStorage)
        array.pBuffer = array._Reallocate(old, count);
    else
    {
        T* next = array._Allocate(count);
        if (array.iSize && next != old)
            std::memmove(next, old, sizeof(T) * array.iSize);
        array._Deallocate(old);
        array.pBuffer = next;
    }
    array.SimpleArrayStorage = count;
}
}

// 006CEE30 / 006CEEA0
template<> void PathSpaces::SetReservedSize(unsigned count) { ReserveRoute(*this, count); }
template<> void PathDoors::SetReservedSize(unsigned count) { ReserveRoute(*this, count); }
