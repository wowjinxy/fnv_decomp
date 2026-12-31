#pragma once
#include <cstddef>

class NiAVObject;
class NiCollisionObject;

// C68900 reads only the common prefix. Handlers determine the payload.
struct CollisionObjectCountContext
{
    void* pCurrentObject;
    bool bRecurse;
    unsigned int uiTraversalFlags;
    union { int iCount; unsigned int uiValue; float fValue; };
    union { void* pUserData; int iOption; };
    void* pAuxiliaryData;
    unsigned int uiFilterFlags;
};

static_assert(sizeof(CollisionObjectCountContext) == 0x1c);
static_assert(offsetof(CollisionObjectCountContext, bRecurse) == 4);
static_assert(offsetof(CollisionObjectCountContext, uiTraversalFlags) == 8);
static_assert(offsetof(CollisionObjectCountContext, iCount) == 12);
static_assert(offsetof(CollisionObjectCountContext, iOption) == 16);

using CollisionObjectCountCallback = void(__cdecl*)(NiCollisionObject*, CollisionObjectCountContext*);
void __cdecl bhkWorld_DoObjectRec(NiAVObject*, CollisionObjectCountContext*, CollisionObjectCountCallback);

namespace FnvWorldWalk {
extern CollisionObjectCountCallback handlers[18]; // 011AFE88 .. 011AFECC
void SetHandler(unsigned index, CollisionObjectCountCallback callback);
}
