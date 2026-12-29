#pragma once
#include "NiPointer.h"

class NiCamera;
// Each menu owns its own view, independent of the borrowed menu instance.
extern NiPointer<NiCamera> g_011da2f4;
extern NiPointer<NiCamera> g_011daa9c;
static_assert(sizeof(NiPointer<NiCamera>) == 4);
