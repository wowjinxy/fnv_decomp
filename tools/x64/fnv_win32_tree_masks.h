#pragma once
#include "NiPointer.h"

class NiRefObject;
class NiTexturingProperty;
// 004F2EE0 identifies the full mask. Only construction, clear, and
// destruction are known for the second slot, so retain its base type.
extern NiPointer<NiTexturingProperty> g_011c7f0c;
extern NiPointer<NiRefObject> g_011c7ef8;
void __cdecl ClearGlobalObjects();
