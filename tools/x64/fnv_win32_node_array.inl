// PC 0101A8E8: four slots for the non-owning NiNode* array.
#include "fnv_win32_trivial_array.h"
#include "BSSimpleArray.h"

using NodePointerArray = BSSimpleArray<NiNode*>;
static_assert(sizeof(NodePointerArray) == 0x10 && sizeof(NiNode*) == 4);
static_assert(offsetof(NodePointerArray, pBuffer) == 4 &&
              offsetof(NodePointerArray, iSize) == 8 &&
              offsetof(NodePointerArray, SimpleArrayStorage) == 12);

template<> NiNode** NodePointerArray::_Allocate(unsigned count) {
    return static_cast<NiNode**>(FormHeap_Allocate(count * sizeof(NiNode*)));
}
template<> void NodePointerArray::_Deallocate(NiNode** buffer) {
    FormHeapFreeAndLog_00401030(buffer);
}
template<> NiNode** NodePointerArray::_Reallocate(NiNode** buffer, unsigned count) {
    return static_cast<NiNode**>(Reallocate(buffer, count * sizeof(NiNode*)));
}

// 006B3EB0 -> 00726BF0 uses placement new without value initialization.
template<> void NodePointerArray::_InitialSetup(unsigned capacity, unsigned initialSize) {
    pBuffer = nullptr;
    iSize = SimpleArrayStorage = 0;
    if (initialSize > capacity) capacity = initialSize;
    if (capacity) {
        pBuffer = _Allocate(capacity);
        SimpleArrayStorage = capacity;
    }
    iSize = initialSize;
}
// 008454F0: 0072BA80 does not destroy pointees. 006A8500 releases the buffer.
template<> void NodePointerArray::Clear(bool freeBuffer) {
    if (!pBuffer) return;
    if (freeBuffer) {
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = 0;
    }
    iSize = 0;
}
template<> unsigned NodePointerArray::GetSize() { return iSize; }
template<> NiNode*& NodePointerArray::GetAt(int index) { return pBuffer[index]; }
