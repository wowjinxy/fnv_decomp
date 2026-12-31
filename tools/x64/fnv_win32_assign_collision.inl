#include "NiAVObject.h"
#include "NiCollisionObject.h"

// 0062BC90: publish ownership before the reciprocal SetSceneObject call.
void NiAVObject::AssignCollisionObject(NiCollisionObject* collision)
{
    m_spCollisionObject = collision;
    auto* current = m_spCollisionObject.m_pObject;
    if (current && current->m_pkSceneObject != this)
        current->SetSceneObject(this);
}
