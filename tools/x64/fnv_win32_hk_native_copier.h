#pragma once
#include "fnv_win32_hk_data_value.h"

struct Registry355;
struct S_00dc3ce0;
struct Object355;
struct Class355;
struct Member355;
struct Value355;
struct Array355;
struct NativeObjectCopier {
    Registry355* registry;
    S_00dc3ce0* tracker;
    int restricted;
    int Copier_fillNativeMembers(char* dstObject, Object355* srcObj) throw();
    int ReadTypedValue(char* address, int mtype, Value355* value, void* structClass, int owningReference) throw();
    int ReadValue(char* address, int mtype, Value355* value, void* structClass, int owningReference) throw();
    int Copier_copyIntoNativeArray(char* address, Member355* member, Array355* srcArray) throw();
    int fillNativeEnumMember(void* destination, const hkClassMember* member, S_00dba990* value, Class355* type) throw();
    Class355* Copier_getMemberClassAndCheck(Member355* member, Object355* object) throw();
};
static_assert(sizeof(NativeObjectCopier) == 12);
