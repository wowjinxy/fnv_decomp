#include "fnv_win32_water_root.h"

extern NiPointer<NiNode> g_011c7c28;
extern TES* g_TES;

// @fnv 0x004e7ff0
NiNode* TESWaterSystem_GetWaterRoot() { return g_011c7c28; }

// @fnv 0x004e8000
void TESWaterSystem_ClearWaterRoot()
{
    if (g_011c7c28.m_pObject)
        g_011c7c28->NiNode_RemoveAllChildren();
    g_011c7c28 = nullptr;
}

// 004E1783: the parent at TES+0C is the object root, not the water LOD root.
static void EnsureWaterRoot()
{
    static_assert(sizeof(NiNode) == 0xac && offsetof(TES, pObjRoot) == 0xc);
    if (!TESWaterSystem_GetWaterRoot())
    {
        g_011c7c28 = new NiNode(0);
        g_TES->pObjRoot->AttachChildInAvailableSlot(static_cast<NiAVObject*>(g_011c7c28.m_pObject), true);
    }
}
