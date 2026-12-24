// Unit-local declaration subset of the supplied layout support header.
// No out-of-unit function bodies are defined here.
#ifndef FNV_LAYOUT_SUPPORT_H
#define FNV_LAYOUT_SUPPORT_H

#include <stddef.h>
#define FNV_JOIN_IMPL(a, b) a##b
#define FNV_JOIN(a, b) FNV_JOIN_IMPL(a, b)
#define FNV_STATIC_ASSERT(condition) typedef char FNV_JOIN(fnv_static_assert_, __LINE__)[(condition) ? 1 : -1]
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 10
FNV_STATIC_ASSERT(sizeof(void*) == 4);
#endif
#line 11
FNV_STATIC_ASSERT(sizeof(long) == 4);
class TESFile;
class TESObjectREFR;
class TESConditionItem;
#include "../include/BSSimpleList.h"
#include "../include/NiTMallocInterface.h"
#include "../include/NiTArray.h"
#include "../include/ENUM_FORM_ID.h"
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 19
FNV_STATIC_ASSERT(sizeof(BSSimpleList<void*>) == 8);
#endif
#line 20
#endif
