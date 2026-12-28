// Typed implementation of NiAVObject's 0x00a5aa20 base initializer.
#include "fnv_startup_scene.h"
#include "NiRTTI.h"
#include "NiCollisionObject.h"
#include "NiNode.h"
#include "NiBound.h"

const NiRTTI* NiAVObject::GetRTTI() const { return &FnvStartup::NiAVObjectRTTI; }

NiAVObject::NiAVObject()
    : m_pkParent(nullptr), m_spCollisionObject(nullptr), m_kWorldBound(nullptr), m_kPropertyList{}, m_uFlags(0x8000e)
{
    m_spControllers = nullptr;
    m_ppkExtra = nullptr;
    m_usExtraDataSize = 0;
    m_usMaxSize = 0;
    NiTransform* transforms[] = {&m_kLocal, &m_kWorld};
    for (auto* transform : transforms)
    {
        for (unsigned row = 0; row < 3; ++row)
            for (unsigned col = 0; col < 3; ++col)
                transform->m_Rotate.m_pEntry[row][col] = row == col ? 1.0f : 0.0f;
        transform->m_Translate.x = transform->m_Translate.y = transform->m_Translate.z = 0.0f;
        transform->m_fScale = 1.0f;
    }
}

void NiAVObject::NiAVObject_SetTranslate_004bc1f0(float x, float y, float z)
{
    m_kLocal.m_Translate.x = x;
    m_kLocal.m_Translate.y = y;
    m_kLocal.m_Translate.z = z;
}
#if !defined(_M_IX86)
// The native x86 owner is NiAVObject in TESObjectCELL (00546780).
void NiNode::NiAVObject_SetAlwaysDraw(bool enabled)
{
    FnvStartup::SetSceneBits(m_uFlags, 0x800, enabled);
    EnsureWorldBound();
    if (enabled && m_kWorldBound)
        reinterpret_cast<NiBound*>(m_kWorldBound)->m_fBoundRadius = 1.0f;
}
#endif
