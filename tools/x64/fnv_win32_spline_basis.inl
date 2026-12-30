#include "NiBSplineBasisData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cstring>
#include <cstddef>

static_assert(sizeof(NiBSplineBasisData) == 0x28);
static_assert(offsetof(NiBSplineBasisData, m_kBasisDegree3) == 8);
const NiRTTI NiBSplineBasisData::ms_RTTI("NiBSplineBasisData", &NiObject::ms_RTTI);
const NiRTTI* NiBSplineBasisData::GetRTTI() const { return &ms_RTTI; }

// A52B60 leaves the four weight slots alone until the first evaluation.
NiBSplineBasisData::NiBSplineBasisData()
{
    m_kBasisDegree3.m_fLastTime = -1.f;
    m_kBasisDegree3.m_iNumControlPoints = 0;
    m_kBasisDegree3.m_iMinControlPoint = 0;
    m_kBasisDegree3.m_iMaxControlPoint = 3;
}
NiObject* __cdecl CreateNiBSplineBasisData() { return new NiBSplineBasisData; }

NiObject* NiBSplineBasisData::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineBasisData;
    NiObject::CopyMemberData(dest, process);
    std::memcpy(&dest->m_kBasisDegree3, &m_kBasisDegree3, sizeof(m_kBasisDegree3));
    return dest;
}

void NiBSplineBasisData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_kBasisDegree3.m_iNumControlPoints);
}
void NiBSplineBasisData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_kBasisDegree3.m_iNumControlPoints);
}
bool NiBSplineBasisData::IsEqual(NiObject* other) const
{
    return NiObject::IsEqual(other) &&
           static_cast<NiBSplineBasisData*>(other)->m_kBasisDegree3.m_iNumControlPoints ==
               m_kBasisDegree3.m_iNumControlPoints;
}
void NiBSplineBasisData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
