#ifndef IMAGESPACEMANAGER_ARRAY_H
#define IMAGESPACEMANAGER_ARRAY_H
#include "../../include/NiTMallocInterface.h"
#include "../../include/NiTNewInterface.h"
#include "../../include/NiTArray.h"
#include "NiMemObject.h"
// yUI CommonLib/Gamebryo/NiTArray.hpp. Boolean receiver evidence: the
// DepthOfFieldTextures::kTextureStates field and covered caller at b8bc20.
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 9
typedef char ImageSpaceTextureStates_size_check[(sizeof(NiTArray<bool, NiTMallocInterface<bool> >) == 16) ? 1 : -1];
#endif
#line 10
#endif
