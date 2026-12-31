#include "NiRTTI.h"
#include "NiViewerStrings.h"

// 011F5EB4, parent 011F4428 (FB62C0).
const NiRTTI NiSwitchNode::ms_kRTTI("NiSwitchNode", &NiNode::ms_kRTTI);

// @fnv 0x00a943f0
const NiRTTI* NiSwitchNode::GetRTTI() const { return &ms_kRTTI; }

// @fnv 0x00a94000
bool NiSwitchNode::IsEqual(NiObject* object) const
{
    if (!NiNode::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiSwitchNode*>(object);
    return m_iIndex == other->m_iIndex && !((m_usFlags ^ other->m_usFlags) & 1);
}

// @fnv 0x00a94680
void NiSwitchNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_iIndex", m_iIndex));
    AppendViewerString(*strings, NiGetViewerString("m_bUpdateOnlyActive", (m_usFlags & 1) != 0));
}
