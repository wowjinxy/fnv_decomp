#pragma once
#include "NiPointer.h"

class NiNode;
extern NiPointer<NiNode> g_011d86bc; // Trees
extern NiPointer<NiNode> g_011d86a8; // Land
extern NiPointer<NiNode> g_011d8690; // Objects

void BGSTerrainManager_SetTreeNode(NiNode* node);
void BGSTerrainManager_FreeLODNodes();
