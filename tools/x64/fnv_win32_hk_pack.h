#ifndef FNV_WIN32_HK_PACK_H
#define FNV_WIN32_HK_PACK_H
#include <cstddef>

class hkClass;
extern hkClass g_0126ca58, g_0126ca88, g_0126cab8, g_0126cae8;

// DBC670 and DBDF30 share a writer receiver and a borrowed descriptor.
struct FUN_00dbdf30_s
{
    int m_kPointA;
    int m_kPointB;
    void __thiscall hkPackfileWriter_setSectionForClass(const hkClass* k, int sectionTag);
};

void __cdecl hkPackfileWriter_getCurrentVersion(char* dst, int capacity);
void __cdecl CopyIfNonEmpty(char* dst, const char* src, int count);
void* __cdecl hkString_memCpy(void* dst, const void* src, unsigned int count);
void __cdecl hkString_memSet(void* dst, int value, unsigned int count);

#endif // FNV_WIN32_HK_PACK_H
