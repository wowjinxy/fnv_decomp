#include "BSDebrisNode.h"
#include "fnv_win32_range_types.h"
#include "NiGeometry.h"
#include "NiSkinInstance.h"

static_assert(sizeof(BSDebrisNode) == 0xb0);
static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc);
static_assert(offsetof(NiSkinInstance, m_pRootParent) == 0x10);

extern const NiRTTI cellBSNodeType;
namespace {
const NiRTTI rangeNodeType("BSRangeNode", &cellBSNodeType);
}
const NiRTTI FnvRangeTypes::Debris("BSDebrisNode", &rangeNodeType);

BSRangeNode::BSRangeNode() : unkAC(1), unkAD(0), unkAE(0), unkAF(255) {}
BSRangeNode::~BSRangeNode() = default;
const NiRTTI* BSRangeNode::GetRTTI() const { return &rangeNodeType; }
const NiRTTI* BSDebrisNode::GetRTTI() const { return &FnvRangeTypes::Debris; }

// C5F5A0: recurse through slot 64 on the original receiver. The skin's
// root is a borrowed reference; neither the child nor the skin moves.
void BSNiNode::ReparentSkinInstances(NiNode* source, NiNode* parent)
{
    if (!source || !parent)
        return;
    for (unsigned i = 0; i < source->m_kChildren.m_usSize; ++i) {
        auto* child = source->m_kChildren.m_pBase[i].m_pObject;
        if (!child)
            continue;
        if (auto* sub = child->IsSceneNode()) {
            ReparentSkinInstances(sub, parent);
        } else if (auto* geometry = child->IsGeometry()) {
            if (auto* skin = geometry->m_spSkinInstance.m_pObject)
                skin->m_pRootParent = parent;
        }
    }
}

// C5FB60 is a direct pass-through to A5DC80, including the clone map.
void BSNiNode::CopyMemberData(BSNiNode* target, CloningProcess* process)
{
    NiNode::CopyMemberData(target, *process);
}

NiObject* BSNiNode::MakeClone(CloningProcess& process)
{
    auto* clone = new BSNiNode;
    CopyMemberData(clone, &process);
    clone->UpdateWorldBound();
    return clone;
}

// C451B0 copies the limits but evaluates the source level against the
// new object; unlike C5FAC0 neither of these clones refreshes bounds.
void BSRangeNode::CopyMemberData(BSRangeNode* target, CloningProcess* process)
{
    BSNiNode::CopyMemberData(target, process);
    target->unkAE = unkAE;
    target->unkAF = unkAF;
    target->SetCurrent(unkAD);
}

NiObject* BSRangeNode::MakeClone(CloningProcess& process)
{
    auto* clone = new BSRangeNode;
    CopyMemberData(clone, &process);
    return clone;
}

NiObject* BSDebrisNode::MakeClone(CloningProcess& process)
{
    auto* clone = new BSDebrisNode;
    CopyMemberData(clone, &process);
    return clone;
}

void BSDebrisNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSRangeNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvRangeTypes::Debris.m_pcName));
}
