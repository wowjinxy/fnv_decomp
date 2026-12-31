#include "fnv_native_stream_bytes.h"

static_assert(offsetof(NiSwitchNode, m_usFlags) == 0xAC);
static_assert(offsetof(NiSwitchNode, m_iIndex) == 0xB0);
static_assert(offsetof(NiStream, m_usNiAVObjectFlags) == 0x284);

// @fnv 0x00a94570
void NiSwitchNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    if (stream.GetFileVersion() < 0x0A000102)
        m_usFlags = (stream.m_usNiAVObjectFlags >> 6) & 0x1FF;
    else
        FnvStartup::ReadStreamValue(stream, m_usFlags);
    FnvStartup::ReadStreamValue(stream, m_iIndex);
    m_usFlags |= 2;
}

// @fnv 0x00a94610
void NiSwitchNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usFlags);
    FnvStartup::WriteStreamValue(stream, m_iIndex);
}
