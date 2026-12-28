// 0106D218, 0106D204 and 0106D1E4 share the three buffer slots.
// The owning object uses NiMemObject; its trivial node storage does not.
#include "PathingAvoidNode.h"
#include "PathingAvoidNodeArray.h"
#include "fnv_win32_trivial_array.h"
#include <type_traits>

using AvoidStorage = BSSimpleArray<PathingAvoidNode, 1024>;
using AvoidOwner = BSSimpleArrayRefCounted<PathingAvoidNode, 1024>;
static_assert(sizeof(PathingAvoidNode)==0x24 && std::is_trivially_destructible_v<PathingAvoidNode>);
static_assert(sizeof(AvoidStorage)==0x10 && sizeof(AvoidOwner)==0x18);
static_assert(sizeof(PathingAvoidNodeArray)==0x18 && offsetof(PathingAvoidNodeArray, m_uiRefCount)==0x14);
static_assert(offsetof(AvoidStorage, pBuffer)==4 && offsetof(AvoidStorage, iSize)==8 &&
              offsetof(AvoidStorage, SimpleArrayStorage)==12);

// 006E3C10, 006DB090, 006E3C40
template<> PathingAvoidNode* AvoidStorage::_Allocate(unsigned count) {
    return static_cast<PathingAvoidNode*>(FormHeap_Allocate(count * sizeof(PathingAvoidNode)));
}
template<> void AvoidStorage::_Deallocate(PathingAvoidNode* items) {
    FormHeapFreeAndLog_00401030(items);
}
template<> PathingAvoidNode* AvoidStorage::_Reallocate(PathingAvoidNode* items, unsigned count) {
    return static_cast<PathingAvoidNode*>(Reallocate(items, count * sizeof(PathingAvoidNode)));
}
// 008454F0: 0072BA80 has no element destructor. Keep the null-buffer early return.
template<> void AvoidStorage::Clear(bool freeBuffer) {
    if (!pBuffer) return;
    if (freeBuffer) {
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = 0;
    }
    iSize = 0;
}
// 006E3A80, 006E3AB0. _InitialSetup is owned by BSCore.
template<> AvoidStorage::BSSimpleArray() { _InitialSetup(0, 0); }
template<> AvoidStorage::~BSSimpleArray() { Clear(true); }
