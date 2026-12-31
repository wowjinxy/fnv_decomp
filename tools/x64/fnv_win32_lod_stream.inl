#include "fnv_native_stream_bytes.h"
#include "fnv_native_nistream.h"
#include <memory>

static_assert(sizeof(NiLODNode) == 0xD4);
static_assert(offsetof(NiLODNode, m_spLODData) == 0xCC);

// @fnv 0x00a994d0
void NiLODNode::LoadBinary(NiStream& stream)
{
    NiSwitchNode::LoadBinary(stream);
    if (stream.GetFileVersion() >= 0x0A00010C)
    {
        stream.ReadLinkID();
        return;
    }

    // This is an inline center and array, without an NiObject group ID.
    auto data = std::make_unique<NiRangeLODData>();
    FnvStartup::ReadStreamValue(stream, data->m_kCenter.x);
    FnvStartup::ReadStreamValue(stream, data->m_kCenter.y);
    FnvStartup::ReadStreamValue(stream, data->m_kCenter.z);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (count > 0x10000000u / sizeof(NiRangeLODData::Range) ||
        count > FnvNif::RemainingBlockBytes(stream) / (2 * sizeof(float)))
        throw std::length_error("Invalid inline LOD range count");
    data->SetRangeCount(count);
    for (unsigned i = 0; i < count; ++i)
    {
        FnvStartup::ReadStreamValue(stream, data->m_pRanges[i].m_fNearPlane);
        FnvStartup::ReadStreamValue(stream, data->m_pRanges[i].m_fFarPlane);
    }
    auto*& current = m_spLODData.m_pObject;
    if (current)
        current->DecRefCount();
    current = data.release();
    current->IncRefCount();
}

// @fnv 0x00a99310
void NiLODNode::SaveBinary(NiStream& stream)
{
    NiSwitchNode::SaveBinary(stream);
    stream.SaveLinkID(m_spLODData.m_pObject);
}
