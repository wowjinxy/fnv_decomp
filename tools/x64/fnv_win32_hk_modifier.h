#pragma once

class hkpConstraintAtom;
class hkpConstraintInstance;
class hkpConstraintOwner;
class hkpModifierConstraintAtom;
struct hkpConstraintInfo;

// D21A60 also reports the atom range. D22090 only receives the four counters.
struct GenericConstraintAtomScheme {
    int maxSizeOfSchema, sizeOfSchemas, numSolverResults, numSolverElemTemps;
    const hkpConstraintAtom* atoms;
    int sizeOfAllAtoms;
};
static_assert(sizeof(GenericConstraintAtomScheme) == 0x18);

void __cdecl hkpConstraintData_getConstraintInfoUtil(const hkpConstraintAtom*, int, GenericConstraintAtomScheme*);
int __cdecl hkpModifierConstraintAtom_addAllModifierDataToConstraintInfo(hkpModifierConstraintAtom*, hkpConstraintInfo&, unsigned char&);
hkpModifierConstraintAtom* __cdecl hkpWorldConstraintUtil_findLastModifier(hkpConstraintInstance*);
void __cdecl hkpWorldConstraintUtil_removeAndDeleteModifier(hkpConstraintInstance*, hkpConstraintOwner*, unsigned int);
