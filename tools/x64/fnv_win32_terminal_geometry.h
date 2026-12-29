#pragma once
#include "NiPointer.h"
class NiNode;

// PC 011DB63C, initialized in global_object_initializers.cpp. Separate
// from both menu roots and the per-terminal +E4 power-button reference.
extern NiPointer<NiNode> g_011db63c;
namespace FnvTerminal {
extern const char Path[]; // [011A0BB0]
inline NiNode* Geometry() { return g_011db63c.m_pObject; }
}
static_assert(sizeof(g_011db63c) == 4);
