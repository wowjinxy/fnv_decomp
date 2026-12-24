// fallout_shared/tesobjectanio_decls.h: TESObjectANIO and what its units call, from include/
#ifndef FNV_TESOBJECTANIO_DECLS_H
#define FNV_TESOBJECTANIO_DECLS_H


extern "C" void* __cdecl _alloca(size_t);
#pragma intrinsic(_alloca)

#include "../../include/TESFile.h"
#include "../../include/TESObjectANIO.h"

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 12
typedef char TESObjectANIOSizeCheck[(sizeof(TESObjectANIO) == 0x3c) ? 1 : -1];
#endif
#line 13
#endif
