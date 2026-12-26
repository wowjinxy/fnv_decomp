#pragma once

class hkpWorld;
class hkpConstraintInstance;
namespace fnv_00d27ac0 {
struct ConstraintPointer;
ConstraintPointer* __cdecl hkpWorldConstraintUtil_addConstraint(void*, hkpConstraintInstance*);
}

void __cdecl hkpWorldConstraintUtil_removeConstraint(hkpConstraintInstance*);
void __cdecl hkpWorldCallbackUtil_fireConstraintAdded(hkpWorld*, hkpConstraintInstance*);
void __cdecl hkpWorldCallbackUtil_fireConstraintRemoved(hkpWorld*, hkpConstraintInstance*);
void __cdecl hkpWorldOperationUtil_addConstraintToCriticalLockedIsland(hkpWorld*, hkpConstraintInstance*);
void __cdecl hkpWorldOperationUtil_removeConstraintFromCriticalLockedIsland(hkpWorld*, hkpConstraintInstance*);
hkpConstraintInstance* __cdecl hkpWorldOperationUtil_addConstraintImmediately(hkpWorld*, hkpConstraintInstance*, int);
