#pragma once

class ShadowSceneNode;

// B60040 reads the manager's four live slots, not two adjacent globals.
extern ShadowSceneNode* DAT_011f91c8[4];
void __cdecl ShadowSceneNode_ProcessAllQueuedLights();
void __fastcall ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode* scene);

class BSPortalGraph;
class ShadowSceneLight;
struct ShadowListItem;
void __fastcall ProcessPortalQueues(BSPortalGraph*);
void __fastcall RemoveQueuedShadowLight(ShadowSceneNode*, int, ShadowSceneLight* const&);
namespace fnv_00b5d040 {
void __fastcall RemoveLightFromNode(ShadowSceneNode*, int, ShadowSceneLight* const*, ShadowListItem*&);
}
struct Obj5;
ShadowSceneLight* __fastcall ShadowSceneNode_AddQueuedShadowLight(ShadowSceneNode*, int, ShadowSceneLight*);
ShadowSceneLight* __fastcall ShadowSceneNode_AddQueuedLight(ShadowSceneNode*, int, ShadowSceneLight*);
void __fastcall ShadowSceneNode_UpdateQueuedDynamicLight(ShadowSceneNode*, int, ShadowSceneLight*);
namespace fnv_00b5d300 {
void __fastcall ProcessPortalLight(ShadowSceneNode*, int, ShadowSceneLight*);
}
bool __cdecl ShadowSceneNode_UpdateQueuedObjectLightingStart(Obj5*, ShadowSceneNode*, bool, bool);
