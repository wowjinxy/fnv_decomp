#pragma once

#include "fnv_win32_shadow_dispatch.h"
namespace fnv_00b5ddf0 {
struct LocalContext;
void __fastcall SetPortalGraph(ShadowSceneNode*, int, LocalContext*);
}

static_assert(offsetof(ShadowSceneNode, pBSPortalGraph) == 0x1e0);
static_assert(offsetof(BSFadeNode, fLastFade) == 0xb4 && offsetof(BSFadeNode, fCurrentFade) == 0xb8);
static_assert(offsetof(TESObjectCELL, references) == 0x6c);
static_assert(offsetof(TESObjectCELL, portalGraph) == 0xa0);

namespace {
void DetachShadowGraph(BSPortalGraph* graph)
{
    if (DAT_011f91c8[0]->pBSPortalGraph == graph)
        fnv_00b5ddf0::SetPortalGraph(DAT_011f91c8[0], 0, nullptr);
}

// 0054B800 -> 00476AE0 -> 00476B00
void TurnFadeNodeOff(BSFadeNode* fade)
{
    fade->fCurrentFade = 0.0f;
    fade->fLastFade = 0.0f;
    fade->SetBit(false, 0x4000u);
}
}

// 00583270: the shadow scene borrows the graph; another cell may
// still hold a strong reference. 0066B0D0 releases before clearing.
void TESWorldSpace::ClearPortalGraph()
{
    auto* graph = PeekPortalGraph();
    if (graph && graph->GetRefCount() == 1) {
        DetachShadowGraph(graph);
        graph->DecRefCount();
        spPortalGraph.node = nullptr;
    }
}

// 00545C10
void TESObjectCELL::ClearPortalGraph()
{
    if (!portalGraph)
        return;
    if (IsInterior())
        DetachShadowGraph(portalGraph);
    portalGraph->DecRefCount();
    portalGraph = nullptr;
    if (auto* world = GetParentWorldSpace())
        world->ClearPortalGraph();
}

// 0054B750: the callbacks can unlink the current entry.
void TESObjectCELL::ClearReference3D()
{
    CellRefLockEnter();
    ClearPortalGraph();
    for (auto* entry = &references; entry;) {
        TESObjectREFR* ref = entry->m_item;
        entry = entry->m_pkNext;
        if (!ref || static_cast<void*>(ref) == ::_g_thePlayer)
            continue;
        if (auto* node = ref->Get3D())
            if (auto* fade = node->IsFadeNode())
                TurnFadeNodeOff(fade);
        ref->Set3D(nullptr, false);
    }
    CellRefLockLeave();
}
