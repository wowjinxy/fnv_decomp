#pragma once
#include "hkBool.h"
#include "hkpSimpleContactConstraintAtom.h"
#include <cstddef>

static_assert(sizeof(hkpSimpleContactConstraintAtom) == 0x30 && sizeof(hkContactPoint) == 32);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_sizeOfAllAtoms) == 2);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_numContactPoints) == 4);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_numReservedContactPoints) == 6);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_numUserDatasForBodyA) == 8);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_numUserDatasForBodyB) == 9);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_contactPointPropertiesStriding) == 10);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_maxNumContactPoints) == 12);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_info) == 16 && sizeof(hkBool) == 1);

int __cdecl RoundUpToBucketSize(int size) throw();
hkpSimpleContactConstraintAtom* __cdecl hkpSimpleContactConstraintAtomUtil_allocateAtom(int, int, int, int);
void __cdecl hkpSimpleContactConstraintAtomUtil_copyContents(
    hkpSimpleContactConstraintAtom*, const hkpSimpleContactConstraintAtom*);
hkpSimpleContactConstraintAtom* __cdecl ShrinkBlockIfSparse(hkpSimpleContactConstraintAtom*, int, hkBool&);
hkpSimpleContactConstraintAtom* __cdecl hkpSimpleContactConstraintAtomUtil_expandOne(
    hkpSimpleContactConstraintAtom*, hkBool*);

namespace FnvContactAtom {
inline unsigned char* properties(hkpSimpleContactConstraintAtom* atom) {
    return reinterpret_cast<unsigned char*>(atom + 1) + atom->m_numReservedContactPoints * sizeof(hkContactPoint);
}
}
