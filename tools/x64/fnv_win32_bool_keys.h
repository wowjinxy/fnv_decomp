#pragma once
#include "fnv_key_equal.h"

// NiStepBoolKey::Register (00A2CE20), Boolean content 5, step mode 5.
// Allocation includes a four-byte element count preceding the key array.
void __cdecl NiStepBoolKey_Copy(BoolKeyA291* dst, const BoolKeyA291* src);
void __cdecl SelectByteByThreshold(float ratio, const BoolKeyA291* first,
                                   const BoolKeyA291* second, unsigned char* result);
void* __cdecl AllocateArr8Array(unsigned int count);

class NiAnimationKey;
bool __cdecl NiBoolKey_GenInterp(float, const NiAnimationKey*, unsigned, unsigned,
                                  unsigned* last, unsigned char stride);
extern "C" unsigned char __cdecl NiBoolKey_GenInterpDefault(float, const void*, int,
                                                            unsigned, unsigned char);
bool __cdecl Runtime_AllocateStorage_00a2ccd0(float, BoolKeyA291*&, unsigned&);
