#pragma once
#include "fnv_win32_scene_lock.h"

class ShadowSceneNode;
class ShadowSceneLight;
template<class T> class NiPointer;
struct ShadowListItem
{
    ShadowListItem* next;
    ShadowListItem* prev;
    ShadowSceneLight* light;
};

// PC 011F9EA0 and 011F9EC0 are independent of the scene-property lock.
extern RecursiveSpinLock g_shadowLightQueueLock;
extern RecursiveSpinLock g_shadowObjectQueueLock;
void __fastcall QueueLightRemoval(ShadowSceneNode*, int, const NiPointer<ShadowSceneLight>&);
