#include "BSBlastNode.h"

// 010C1EB4 and 010C20D4: the stream, link and comparison slots call
// through to C45220..C45380. Damage stages additionally gate slots 41-43.
class BSDamageStage : public BSRangeNode
{
public:
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateSelectedDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;
};
static_assert(sizeof(BSBlastNode) == 0xb0 && sizeof(BSDamageStage) == 0xb0);

const NiRTTI FnvRangeTypes::Blast("BSBlastNode", &rangeNodeType);
const NiRTTI FnvRangeTypes::Damage("BSDamageStage", &rangeNodeType);

BSBlastNode::~BSBlastNode() = default;
const NiRTTI* BSBlastNode::GetRTTI() const { return &FnvRangeTypes::Blast; }
const NiRTTI* BSDamageStage::GetRTTI() const { return &FnvRangeTypes::Damage; }

NiObject* __cdecl BSBlastNode_CreateObject() { return new BSBlastNode; }
NiObject* __cdecl BSDamageStage_CreateObject() { return new BSDamageStage; }

void BSBlastNode::CopyMemberData(BSBlastNode* target, CloningProcess* process)
{
    BSRangeNode::CopyMemberData(target, process);
}

NiObject* BSBlastNode::MakeClone(CloningProcess& process)
{
    auto* clone = new BSBlastNode;
    CopyMemberData(clone, &process);
    return clone;
}

NiObject* BSDamageStage::MakeClone(CloningProcess& process)
{
    auto* clone = new BSDamageStage;
    CopyMemberData(clone, &process);
    return clone;
}

void BSBlastNode::LoadBinary(NiStream& s) { BSRangeNode::LoadBinary(s); }
void BSBlastNode::LinkObject(NiStream& s) { BSRangeNode::LinkObject(s); }
bool BSBlastNode::RegisterStreamables(NiStream& s) { return BSRangeNode::RegisterStreamables(s); }
void BSBlastNode::SaveBinary(NiStream& s) { BSRangeNode::SaveBinary(s); }
bool BSBlastNode::IsEqual(NiObject* other) const { return BSRangeNode::IsEqual(other); }

void BSBlastNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSRangeNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvRangeTypes::Blast.m_pcName));
}

void BSDamageStage::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSRangeNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvRangeTypes::Damage.m_pcName));
}

void BSDamageStage::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    if (!(m_uFlags & 1))
        NiNode::UpdateDownwardPass(data, flags);
}

void BSDamageStage::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    if (!(m_uFlags & 1))
        NiNode::UpdateSelectedDownwardPass(data, flags);
}

// A5E1F0 is a separate entry in ninode.cpp, not the AVObject leaf pass.
void __fastcall NiNode_UpdateRigidDownwardPass(NiNode*, int, NiUpdateData&, unsigned);
void BSRangeNode::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    NiNode_UpdateRigidDownwardPass(this, 0, data, flags);
}

void BSDamageStage::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    if (!(m_uFlags & 1))
        BSRangeNode::UpdateRigidDownwardPass(data, flags);
}
