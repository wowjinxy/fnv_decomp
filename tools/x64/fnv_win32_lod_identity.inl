#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_viewer_strings.inl"

// 011F5F1C, parent 011F5EB4 (FB6450).
const NiRTTI NiLODNode::ms_kRTTI("NiLODNode", &NiSwitchNode::ms_kRTTI);

// @fnv 0x00a994c0
const NiRTTI* NiLODNode::GetRTTI() const { return &ms_kRTTI; }

// @fnv 0x00a99400
bool NiLODNode::IsEqual(NiObject* object) const
{
    if (!NiSwitchNode::IsEqual(object))
        return false;
    const auto* a = m_spLODData.m_pObject;
    auto* b = static_cast<NiLODNode*>(object)->m_spLODData.m_pObject;
    if (!a || !b)
        return a == b;
    // A99453 jumps to success for different LOD payload classes.
    return a->GetRTTI() != b->GetRTTI() || a->IsEqual(b);
}

// @fnv 0x00a99760
void NiLODNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSwitchNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    if (auto* data = m_spLODData.m_pObject)
        data->GetViewerStrings(strings);
    else
        // AppendViewerString takes ownership; duplicate PC literal 010A0C64.
        AppendViewerString(*strings, FormatViewerLine("", sizeof("NULL LOD Data"), "NULL LOD Data"));
}
