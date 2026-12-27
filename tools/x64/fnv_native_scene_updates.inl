// Native scene update methods shared by the Win32 game and the scene checks.
// Keep NiAVObject's base vtable separate from overrides in NiNode.
#include "NiCullingProcess.h"
#include "NiTListItem.h"
#include "NiUpdateData.h"

#if defined(_M_IX86)
// PC 00A59C60 and 00A59C90: the downward slots differ (41 vs 42).
// A child can be reparented during the pass. Read its parent afterwards.
void NiAVObject::Update(NiUpdateData& data)
{
    UpdateDownwardPass(data, 0);
    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}

void NiAVObject::UpdateSelected(NiUpdateData& data)
{
    UpdateSelectedDownwardPass(data, 0);
    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}

// 00A5DB30: unlike the entry passes, snapshot the parent BEFORE bounds.
void NiNode::UpdateUpwardPass()
{
    NiNode* parent = m_pkParent;
    UpdateWorldBound();
    if (parent)
        parent->UpdateUpwardPass();
}

// PC NiAVObject 0109B00C and NiNode 0109B5AC slots 37, 38, 45
// all target 00A89AF0 (ret 4), also on NiGeometry and NiTriShape.
void NiAVObject::SetMaterialNeedsUpdate(bool) {}
void NiAVObject::SetDefaultMaterialNeedsUpdateFlag(bool) {}
void NiAVObject::UpdateEffectsDownward(NiDynamicEffectState*) {}
#endif

// PC 0x00a5d7c0, property slot 36. Fetch the next controller after Update.
void NiProperty::Update(NiUpdateData& data)
{
    for (auto* c = m_spControllers; c; c = c->m_spNext.m_pObject)
        c->Update(data);
}

// PC 0x004eff50 calls 0x004f0000 (cached flag), not 0x00a5a110
// (search the list). Advance the list cursor before invoking a property.
void NiAVObject::UpdateTimeControllers(NiUpdateData& data, bool properties)
{
    if (properties && (m_uFlags & 0x40000u)) {
        auto* pos = m_kPropertyList.m_pkHead;
        while (pos) {
            auto* entry = pos;
            pos = pos->m_pkNext;
            auto* property = entry->m_element.m_pObject;
            if (property && property->m_spControllers)
                property->Update(data);
        }
    }
    for (auto* c = m_spControllers; c; c = c->m_spNext.m_pObject)
        c->Update(data);
}

// PC 0x00a5a140: the parent-state argument is unused on a plain AV object.
void NiAVObject::UpdatePropertiesDownwardPass(NiPropertyState*)
{
    for (auto* pos = m_kPropertyList.m_pkHead; pos; pos = pos->m_pkNext) {
        const auto* property = pos->m_element.m_pObject;
        if (property && property->m_spControllers) {
            m_uFlags |= 0x40000u;
            return;
        }
    }
    m_uFlags &= ~0x40000u;
}

// PC 0x00a5a030, 0x00a59f90. These gates are bytes after the float,
// not fields in the time union.
void NiAVObject::UpdateControllers(NiUpdateData& data)
{
    UpdateTimeControllers(data, true);
}

void NiAVObject::UpdateDownwardPass(NiUpdateData& data, unsigned)
{
    if (data.pad1)
        UpdateTimeControllers(data, true);
    UpdateWorldData(data);
    UpdateWorldBound();
}

// Both slots +0xa8 and +0xac in 0x0109b00c point to 0x00a59fd0.
// The qualified call keeps the shared base behavior even on a subclass
// that overrides only its rigid update.
void NiAVObject::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    NiAVObject::UpdateRigidDownwardPass(data, flags);
}

void NiAVObject::UpdateRigidDownwardPass(NiUpdateData& data, unsigned)
{
    const char previous = data.pad1;
    data.pad1 = static_cast<char>((m_uFlags >> 3) & 1u);
    UpdateTimeControllers(data, true);
    data.pad1 = previous;
    if ((m_uFlags & 4u) && !data.pad2) {
        UpdateWorldData(data);
        UpdateWorldBound();
    }
}

// PC 0x00a59d80
void NiAVObject::UpdateTransformAndBounds(NiUpdateData& data)
{
    if (m_uFlags & 4u) {
        UpdateWorldData(data);
        UpdateWorldBound();
    }
}

// PC 0x0109b00c + 0xbc -> 0x00a29680 (ret); +0xd4 -> 0x00a89af0
// (ret 4). A plain NiAVObject has neither child bounds nor visible geometry.
void NiAVObject::UpdateWorldBound() {}
void NiAVObject::OnVisible(NiCullingProcess&) {}

// PC 0x00a59e00. Cull asks the culler to process this object; OnVisible
// is the separate virtual callback invoked by the culler.
void NiAVObject::Cull(NiCullingProcess& culler)
{
    if (!(m_uFlags & 1u))
        culler.Process(this);
}

// PC 0x00a5dbe0
void NiNode::OnVisible(NiCullingProcess& culler)
{
    const auto* bound = reinterpret_cast<const NiBound*>(m_kWorldBound);
    if (!bound || bound->m_fRadius == 0.0f)
        return;
    for (unsigned index = 0, count = GetNumChildren(); index < count; ++index)
        if (auto* child = GetChildAt(index))
            child->Cull(culler);
}
