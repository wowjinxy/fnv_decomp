#include "NiDefaultBound.h"

void __fastcall NiNode_UpdateRigidDownwardPass(NiNode*, int, NiUpdateData&, unsigned);
namespace fnv_00a5e280 {
void __fastcall UpdateChildControllers(NiNode*, int, NiUpdateData&);
}

namespace {
void CopySwitchBound(NiSwitchNode& node, NiAVObject& child)
{
    auto& dest = *reinterpret_cast<NiBound*>(node.m_kWorldBound);
    const auto& src = child.m_kWorldBound ?
        *reinterpret_cast<const NiBound*>(child.m_kWorldBound) : DAT_011f4288;
    dest.m_kCenter = src.m_kCenter;
    dest.m_fRadius = src.m_fRadius;
}

enum class SwitchPass { Full, Selected, Rigid };

void UpdateActiveChild(NiSwitchNode& node, NiUpdateData& data, unsigned flags, SwitchPass pass)
{
    ++node.m_uiRevID;
    if (pass == SwitchPass::Full) {
        if (data.pad1)
            node.UpdateTimeControllers(data, true);
    } else {
        const char saved = data.pad1;
        data.pad1 = (node.m_uFlags >> 3) & 1;
        node.UpdateTimeControllers(data, true);
        data.pad1 = saved;
    }
    node.UpdateWorldData(data);
    if (node.m_iIndex < 0)
        return;
    auto* child = node.m_kChildren.m_pBase[node.m_iIndex].m_pObject;
    if (!child)
        return;
    if (pass == SwitchPass::Full)
        child->UpdateDownwardPass(data, flags);
    else if (child->m_uFlags & 2) {
        if (pass == SwitchPass::Rigid || (child->m_uFlags & 16))
            child->UpdateRigidDownwardPass(data, flags);
        else
            child->UpdateSelectedDownwardPass(data, flags);
    }
    // Callbacks may change the index or revision. The bound still
    // belongs to the original child, even if it skipped its pass.
    node.m_kChildRevID.SetAt(node.m_iIndex, node.m_uiRevID);
    CopySwitchBound(node, *child);
}
}

// @fnv 0x00a94300
void NiSwitchNode::UpdateControllers(NiUpdateData& data)
{
    if (!(m_usFlags & 1))
        return fnv_00a5e280::UpdateChildControllers(this, 0, data);
    if (m_iIndex >= 0) {
        UpdateTimeControllers(data, true);
        if (auto* child = m_kChildren.m_pBase[m_iIndex].m_pObject)
            child->UpdateControllers(data);
    }
}

// @fnv 0x00a93f90
void NiSwitchNode::UpdateWorldBound()
{
    if (!(m_usFlags & 1))
        return NiNode::UpdateWorldBound();
    auto* child = m_iIndex < 0 ? nullptr : m_kChildren.m_pBase[m_iIndex].m_pObject;
    if (child)
        CopySwitchBound(*this, *child);
    else
        reinterpret_cast<NiBound*>(m_kWorldBound)->m_fRadius = 0;
}

// @fnv 0x00a94040
void NiSwitchNode::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_usFlags = (m_usFlags & ~2u) | (data.pad1 ? 2u : 0u);
    m_fSavedTime = data.fTime;
    if (m_usFlags & 1)
        UpdateActiveChild(*this, data, flags, SwitchPass::Full);
    else
        NiNode::UpdateDownwardPass(data, flags);
}

// @fnv 0x00a94130
void NiSwitchNode::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_fSavedTime = data.fTime;
    if (m_usFlags & 1)
        UpdateActiveChild(*this, data, flags, SwitchPass::Selected);
    else
        NiNode::UpdateSelectedDownwardPass(data, flags);
}

// @fnv 0x00a94220
void NiSwitchNode::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_fSavedTime = data.fTime;
    if (m_usFlags & 1)
        UpdateActiveChild(*this, data, flags, SwitchPass::Rigid);
    else
        NiNode_UpdateRigidDownwardPass(this, 0, data, flags);
}
