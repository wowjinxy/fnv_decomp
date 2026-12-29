// PC array views used by cell, path and menu callers. These element
// types both have a four-byte stride; do not instantiate arbitrary arrays.
#include <cstddef>
#include "BSSimpleArray.h"

class NavMeshInfo;
using FormWordArray = BSSimpleArray<unsigned>;
using CellMeshArray = BSSimpleArray<NavMeshInfo*>;

static_assert(sizeof(FormWordArray) == 16 && sizeof(CellMeshArray) == 16);
static_assert(offsetof(FormWordArray, pBuffer) == 4 && offsetof(FormWordArray, iSize) == 8);
static_assert(offsetof(CellMeshArray, pBuffer) == 4 && offsetof(CellMeshArray, iSize) == 8);

// 0044DDC0: logical count, not allocated size.
template<> unsigned FormWordArray::GetSize() { return iSize; }
template<> unsigned CellMeshArray::GetSize() { return iSize; }

// 00877A30: return the address of the slot. In the mesh case that
// address is not the mesh pointer stored in the slot.
template<> unsigned* FormWordArray::GetAtPointer(int index) { return pBuffer + index; }
template<> unsigned& FormWordArray::GetAt(unsigned index) { return pBuffer[index]; }
template<> NavMeshInfo*& CellMeshArray::GetAt(unsigned index) { return pBuffer[index]; }

// 006A7AD0 forwards the index to 00877A30, without a size check.
template<> unsigned& FormWordArray::GetAt(int index) { return *GetAtPointer(index); }
template<> NavMeshInfo*& CellMeshArray::GetAt(int index) { return GetAt(static_cast<unsigned>(index)); }
