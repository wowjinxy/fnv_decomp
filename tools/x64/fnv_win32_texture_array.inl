// 01071AEC: borrowed NiAVObject pointers. 00753070 initializes 0,0;
// 007530A0 clears the buffer through 008454F0, not the pointed-to objects.
#include "fnv_win32_trivial_array.h"

template<> TextureObjectArray::BSSimpleArray()
    : pBuffer(nullptr), iSize(0), SimpleArrayStorage(0) {}
template<> TextureObjectArray::~BSSimpleArray()
{
    if (!pBuffer) return;
    _Deallocate(pBuffer);
    pBuffer = nullptr;
    SimpleArrayStorage = 0;
    iSize = 0;
}
template<> NiAVObject** TextureObjectArray::_Allocate(unsigned count)
{
    return static_cast<NiAVObject**>(FormHeap_Allocate(count * sizeof(NiAVObject*)));
}
template<> void TextureObjectArray::_Deallocate(NiAVObject** buffer)
{
    FormHeapFreeAndLog_00401030(buffer);
}
template<> NiAVObject** TextureObjectArray::_Reallocate(NiAVObject** buffer, unsigned count)
{
    return static_cast<NiAVObject**>(Reallocate(buffer, count * sizeof(NiAVObject*)));
}
