#include "NiTextKeyExtraData.h"
#include "fnv_native_stream_bytes.h"

// A578D0 / A57930. Inline strings are a read-only legacy format.
void TimedTextEntry::LoadBinary(NiStream& stream)
{
    FnvStartup::ReadStreamValue(stream, m_fTime);
    if (stream.m_uiNifFileVersion < 0x14010001)
        stream.ReadFixedString(m_kText);
    else
        stream.ReadStringTableEntry(m_kText);
}

void TimedTextEntry::SaveBinary(NiStream& stream)
{
    FnvStartup::WriteStreamValue(stream, m_fTime);
    stream.WriteFixedString(m_kText);
}
