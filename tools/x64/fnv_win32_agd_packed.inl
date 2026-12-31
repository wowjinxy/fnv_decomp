#include "BSPackedAdditionalGeometryData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(BSPackedAdditionalGeometryData) == 0x34 &&
              offsetof(BSPackedAdditionalGeometryData, m_uiShaderDeclarationIndex) == 0x2c &&
              offsetof(BSPackedAdditionalGeometryData, m_uiUnknownValue) == 0x30);

const NiRTTI BSPackedAdditionalGeometryData::ms_RTTI("BSPackedAdditionalGeometryData",
                                                    &NiAdditionalGeometryData::ms_RTTI);
const NiRTTI* BSPackedAdditionalGeometryData::GetRTTI() const { return &ms_RTTI; }
bool BSPackedAdditionalGeometryData::IsPacked() const { return true; }

NiObject* __cdecl BSPackedAdditionalGeometryData_CreateObject()
{
    return new BSPackedAdditionalGeometryData;
}

void BSPackedAdditionalGeometryData::LoadBinary(NiStream& stream)
{
    NiAdditionalGeometryData::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_uiShaderDeclarationIndex);
    FnvStartup::ReadStreamValue(stream, m_uiUnknownValue);
}

void BSPackedAdditionalGeometryData::SaveBinary(NiStream& stream)
{
    NiAdditionalGeometryData::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiShaderDeclarationIndex);
    FnvStartup::WriteStreamValue(stream, m_uiUnknownValue);
}

bool BSPackedAdditionalGeometryData::IsEqual(NiObject* other) const
{
    if (!NiAdditionalGeometryData::IsEqual(other))
        return false;
    auto* rhs = static_cast<BSPackedAdditionalGeometryData*>(other);
    return m_uiShaderDeclarationIndex == rhs->m_uiShaderDeclarationIndex &&
           m_uiUnknownValue == rhs->m_uiUnknownValue;
}

void BSPackedAdditionalGeometryData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiAdditionalGeometryData::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiShaderDeclarationIndex", m_uiShaderDeclarationIndex));
}
