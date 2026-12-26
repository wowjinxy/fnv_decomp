#pragma once
#include <cstddef>

struct StructureLayoutRules {
    unsigned char m_ucBytesInPointer;
    unsigned char m_bLittleEndian;
    unsigned char m_bReusePaddingOptimization;
    unsigned char m_bEmptyBaseClassOptimization;
};
static_assert(sizeof(StructureLayoutRules) == 4);
static_assert(offsetof(StructureLayoutRules, m_bLittleEndian) == 1);
extern const StructureLayoutRules fnvHkHostLayout;
extern const char fnvHkVersion[];
const char* __cdecl hkVersionUtil_getCurrentVersion();
int __cdecl hkString_memCmp(const unsigned char*, const unsigned char*, unsigned int);

inline const unsigned char* fnvHkHostBytes() {
    return reinterpret_cast<const unsigned char*>(&fnvHkHostLayout);
}
