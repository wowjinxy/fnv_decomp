#include "fnv_win32_world_walk.h"

static_assert(offsetof(NiAVObject, m_spCollisionObject) == 0x1c);
static_assert(offsetof(NiAVObject, m_uFlags) == 0x30);
static_assert(offsetof(NiNode, m_kChildren) == 0x9c);

// @fnv 0x00c68900
void __cdecl bhkWorld_DoObjectRec(NiAVObject* object, CollisionObjectCountContext* data,
                                 CollisionObjectCountCallback callback)
{
    if (!object)
        return;
    NiCollisionObject* collision = object->m_spCollisionObject.m_pObject;
    auto* havok = collision ? collision->IsBhkNiCollisionObject() : nullptr;
    if (!data->uiTraversalFlags)
        object->m_uFlags = (object->m_uFlags & ~0x10u) | 6u;
    if (havok)
        callback(havok, data);

    // The callback can stop descent. The PC also reloads size after each child.
    if (data->bRecurse)
        if (NiNode* node = object->IsSceneNode())
            for (unsigned i = 0; i < node->m_kChildren.m_usSize; ++i)
                bhkWorld_DoObjectRec(node->m_kChildren.m_pBase[i].m_pObject, data, callback);
}
