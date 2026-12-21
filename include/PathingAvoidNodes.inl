#pragma once

#include "PathingAvoidNode.h"
#include "PathingAvoidNodeArray.h"
#include "fnv_native_allocator.h"
#include <cstddef>
#include <cstring>
#include <new>
#include <type_traits>

static_assert(sizeof(void*) != 4 || sizeof(PathingAvoidNodeArray) == 0x18, "Win32 avoidance array");
static_assert(sizeof(void*) != 4 || offsetof(PathingAvoidNodeArray, m_uiRefCount) == 0x14, "Reference base at +10h");
static_assert(sizeof(void*) != 4 || sizeof(PathingAvoidNode) == 0x24, "Win32 avoidance record");
static_assert(sizeof(void*) != 4 || offsetof(PathingAvoidNode, fRadius) == 0x18, "Avoidance radius");
static_assert(sizeof(void*) != 4 || offsetof(PathingAvoidNode, m_fPathingCostCur) == 0x1c, "Avoidance cost");
static_assert(sizeof(void*) != 4 || offsetof(PathingAvoidNode, eType) == 0x20, "Avoidance type");
static_assert(std::is_trivially_copyable<PathingAvoidNode>::value, "PC copies nine words");

// 006E3C10, 006DB090, 006E3C40: only the array object uses NiMemObject.
template <>
PathingAvoidNode* BSSimpleArray<PathingAvoidNode>::_Allocate(unsigned int count)
{
    return static_cast<PathingAvoidNode*>(::operator new(count * sizeof(PathingAvoidNode)));
}

template <>
void BSSimpleArray<PathingAvoidNode>::_Deallocate(PathingAvoidNode* items)
{
    ::operator delete(items);
}

template <>
PathingAvoidNode* BSSimpleArray<PathingAvoidNode>::_Reallocate(PathingAvoidNode* items, unsigned int count)
{
    return static_cast<PathingAvoidNode*>(FnvMemory::Reallocate(items, count * sizeof(PathingAvoidNode)));
}

// 008454F0: 0072BA80 does no work for this element type.
template <>
void BSSimpleArray<PathingAvoidNode>::Clear(bool freeBuffer)
{
    if (pBuffer && freeBuffer)
    {
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = 0;
    }
    iSize = 0;
}

// 006E3A80 calls initial setup with both arguments zero.
template <>
BSSimpleArray<PathingAvoidNode>::BSSimpleArray()
{
    _InitialSetup(0, 0);
}

template <>
BSSimpleArray<PathingAvoidNode>::~BSSimpleArray()
{
    Clear(true);
}

// 006E3960, 006E39D0. The base array's second Clear sees a null buffer.
BSSimpleArrayRefCounted<PathingAvoidNode, 1024>::BSSimpleArrayRefCounted() = default;
BSSimpleArrayRefCounted<PathingAvoidNode, 1024>::~BSSimpleArrayRefCounted()
{
    Clear(true);
}

// 006E3850, 006E38B0: compiler-owned tables, including the secondary
// deleting destructor thunk that adjusts the NiRefObject pointer by -0x10.
PathingAvoidNodeArray::PathingAvoidNodeArray() = default;
PathingAvoidNodeArray::~PathingAvoidNodeArray() = default;

// 006E3C90: no zero-fill on placement construction.
template <>
void BSSimpleArray<PathingAvoidNode>::InitializeItems(PathingAvoidNode* items, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
        ::new (items + i) PathingAvoidNode;
}

// 006E3E70 copies in increasing or decreasing order for overlap.
template <>
void BSSimpleArray<PathingAvoidNode>::MoveItems(PathingAvoidNode* dst, const PathingAvoidNode* src, unsigned int count)
{
    if (count)
        std::memmove(dst, src, count * sizeof(PathingAvoidNode));
}

// 006E3D30: only a completely preserved buffer takes the realloc path.
template <>
void BSSimpleArray<PathingAvoidNode>::ReallocateStorage(unsigned int capacity, unsigned int preserve)
{
    if (!pBuffer)
    {
        pBuffer = _Allocate(capacity);
        SimpleArrayStorage = capacity;
    }
    else if (preserve == SimpleArrayStorage)
        pBuffer = _Reallocate(pBuffer, capacity);
    else
    {
        PathingAvoidNode* fresh = _Allocate(capacity);
        MoveItems(fresh, pBuffer, preserve);
        _Deallocate(pBuffer);
        pBuffer = fresh;
    }
}

// 006E3AD0: explicit size requests grow exactly, unlike append.
template <>
void BSSimpleArray<PathingAvoidNode>::SetSize(unsigned int count, bool shrink)
{
    if (!count)
    {
        Clear(shrink);
        return;
    }
    if (count < iSize)
    {
        iSize = count;
        if (shrink && count <= SimpleArrayStorage / 4)
        {
            ReallocateStorage(count, count);
            SimpleArrayStorage = count;
        }
        return;
    }
    if (count > SimpleArrayStorage)
    {
        ReallocateStorage(count, iSize);
        SimpleArrayStorage = count;
    }
    InitializeItems(pBuffer + iSize, count - iSize);
    iSize = count;
}

// 00905A10 and 009A3910.
template <>
unsigned int BSSimpleArray<PathingAvoidNode>::ReserveIndex()
{
    if (iSize == SimpleArrayStorage)
    {
        const unsigned int capacity = SimpleArrayStorage;
        const unsigned int next = !capacity ? 4 : (capacity > 1024 ? capacity + 1024 : capacity * 2);
        ReallocateStorage(next, iSize);
        SimpleArrayStorage = next;
    }
    return iSize++;
}

// 00905450 consumes one complete node, including the second point.
template <>
unsigned int BSSimpleArray<PathingAvoidNode>::Add(const PathingAvoidNode& node)
{
    const unsigned int index = ReserveIndex();
    InitializeItems(pBuffer + index, 1);
    std::memcpy(pBuffer + index, &node, sizeof(node));
    return index;
}

// 006A1400 forwards to 006A1490, returning a record address, not a Boolean.
template <>
PathingAvoidNode& BSSimpleArray<PathingAvoidNode>::GetAt(unsigned int index)
{
    return pBuffer[index];
}

PathingAvoidNode* PathingAvoidNodeArray::BSSimpleArray_PathingAvoidNode_1024_GetAt(unsigned int index)
{
    return &GetAt(index);
}

void PathingAvoidNodeArray::BSSimpleArray_PathingAvoidNode_1024_SetSize(unsigned int count, bool shrink)
{
    SetSize(count, shrink);
}
