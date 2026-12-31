#include "NiSortAdjustNode.h"
#include "NiCullingProcess.h"
#include "NiRTTI.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiSortAdjustNode) == 0xb0);
static_assert(offsetof(NiSortAdjustNode, m_eSortingMode) == 0xac);
static_assert(offsetof(NiCullingProcess, m_pkVisibleSet) == 8);

const NiRTTI NiSortAdjustNode::ms_kRTTI("NiSortAdjustNode", &NiNode::ms_kRTTI);
const NiRTTI* NiSortAdjustNode::GetRTTI() const { return &ms_kRTTI; }

NiObject* __cdecl NiSortAdjustNode_CreateObject()
{
    return new NiSortAdjustNode;
}

NiObject* NiSortAdjustNode::MakeClone(CloningProcess& process)
{
    auto* copy = new NiSortAdjustNode;
    NiNode::CopyMemberData(copy, process);
    copy->m_eSortingMode = m_eSortingMode;
    return copy;
}

// A95440 signed comparison. Older files also carry an unused object link.
void NiSortAdjustNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_eSortingMode);
    if (m_eSortingMode >= 2)
        m_eSortingMode = 0;
    if (stream.GetFileVersion() < 0x14000004)
        stream.ReadLinkID();
}

void NiSortAdjustNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
    if (stream.GetFileVersion() < 0x14000004)
        stream.GetLoadedObject();
}

void NiSortAdjustNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_eSortingMode);
}

bool NiSortAdjustNode::IsEqual(NiObject* other) const
{
    return NiNode::IsEqual(other)
        && m_eSortingMode == static_cast<NiSortAdjustNode*>(other)->m_eSortingMode;
}

namespace {
struct SortVisiblePrefix
{
    NiAVObject** objects;
    unsigned count;
};
}

// A95350: children can replace the visible list; snapshot only mode and count.
void NiSortAdjustNode::OnVisible(NiCullingProcess& culler)
{
    const bool set = m_eSortingMode == 1;
    const unsigned first = static_cast<SortVisiblePrefix*>(culler.m_pkVisibleSet)->count;
    NiNode::OnVisible(culler);
    auto* visible = static_cast<SortVisiblePrefix*>(culler.m_pkVisibleSet);
    for (unsigned i = first, end = visible->count; i < end; ++i) {
        auto& flags = visible->objects[i]->m_uFlags;
        flags = set ? flags | 0x40u : flags & ~0x40u;
    }
}
