#pragma once
#include "NiPointer.h"
class NiNode;

// FA23C0 / FA23E0. The first slot owns a BSMultiBoundNode, the second
// a plain NiNode. WeatherRoot (0054F4F0) borrows the second pointer.
extern NiPointer<NiNode> g_011deb34;
extern NiPointer<NiNode> g_011deda4;
// FA2400 / FD8E50: the master particle manager at root slot 5.
extern NiPointer<NiNode> g_011ded58;
static_assert(sizeof(NiPointer<NiNode>) == 4);
