#pragma once
// CB0FA0, CB10D0, CB1090 and CB1410 use untagged character pointers.
int __cdecl hkString_strCmp(const char* left, const char* right);
int __cdecl hkString_strLen(const char* text);
void __cdecl hkString_strCpy(char* dst, const char* src);
char* __cdecl hkString_strDup_00cb1410(const char* src);
