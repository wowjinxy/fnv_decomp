#pragma once
#include "hkClass.h"
#include "hkClassMember.h"
#include <cstddef>

// PC 011B6AB0: the +4, +8 and +10 labels are columns, not arrays.
struct FnvHkMemberType {
    int id;
    const char* name;
    short size;
    short alignment;
};
static_assert(sizeof(FnvHkMemberType) == 12 && offsetof(FnvHkMemberType, name) == 4);
static_assert(offsetof(FnvHkMemberType, size) == 8 && offsetof(FnvHkMemberType, alignment) == 10);
#ifdef FNV_DEFINE_HK_MEMBER_TYPES
extern const FnvHkMemberType fnvHkMemberTypes[] = {
    {0, "void", -1, -1},
    {1, "hkBool", 1, 1},
    {2, "hkChar", 1, 1},
    {3, "hkInt8", 1, 1},
    {4, "hkUint8", 1, 1},
    {5, "hkInt16", 2, 2},
    {6, "hkUint16", 2, 2},
    {7, "hkInt32", 4, 4},
    {8, "hkUint32", 4, 4},
    {9, "hkInt64", 8, 8},
    {10, "hkUint64", 8, 8},
    {11, "hkReal", 4, 4},
    {12, "hkVector4", 16, 16},
    {13, "hkQuaternion", 16, 16},
    {14, "hkMatrix3", 48, 16},
    {15, "hkRotation", 48, 16},
    {16, "hkQsTransform", 48, 16},
    {17, "hkMatrix4", 64, 16},
    {18, "hkTransform", 64, 16},
    {19, "hkZero", -1, -1},
    {20, "hkPointer", 4, 4},
    {21, "hkFunctionPointer", 4, 4},
    {22, "hkArray", 12, 4},
    {23, "hkInplaceArray", -1, -1},
    {24, "hkEnum", -1, -1},
    {25, "hkStruct", -1, -1},
    {26, "hkSimpleArray", 8, 4},
    {27, "hkHomogeneousArray", 12, 4},
    {28, "hkVariant", 8, 4},
    {29, "char*", 4, 4},
    {30, "hkUlong", 4, 4},
    {31, "hkFlags", -1, -1},
    {32, "hkHalf", 2, 2},
    {33, "hkStringPtr", 4, 4},
    {34, "hkTypeMax", -1, -1},
};
static_assert(sizeof(fnvHkMemberTypes) == 35 * 12);
#else
extern const FnvHkMemberType fnvHkMemberTypes[35];
#endif
static_assert(sizeof(hkClass) == 48 && sizeof(hkClassMember) == 24);
static_assert(offsetof(hkClassMember, m_type) == 12 && offsetof(hkClassMember, m_offset) == 18);
unsigned __fastcall GetNumMembers(const hkClass*);
int __fastcall GetMemberAlignment(const hkClassMember*);
int __fastcall GetMemberSize(const hkClassMember*);
int __fastcall GetObjectSize(const hkClass*);
const FnvHkMemberType* __cdecl hkClassMember_getClassMemberTypeProperties(int);
