#include "NiBSplineData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_nistream.h"
#include <new>

static_assert(sizeof(NiBSplineData) == 0x18);
static_assert(offsetof(NiBSplineData, m_pafControlPoints) == 8 &&
              offsetof(NiBSplineData, m_pasCompactControlPoints) == 12 &&
              offsetof(NiBSplineData, m_uiControlPointCount) == 16 &&
              offsetof(NiBSplineData, m_uiCompactControlPointCount) == 20);
const NiRTTI NiBSplineData::ms_RTTI("NiBSplineData", &NiObject::ms_RTTI);
const NiRTTI* NiBSplineData::GetRTTI() const { return &ms_RTTI; }

NiBSplineData::NiBSplineData()
    : m_pafControlPoints(nullptr), m_pasCompactControlPoints(nullptr),
      m_uiControlPointCount(0), m_uiCompactControlPointCount(0) {}
NiBSplineData::~NiBSplineData()
{
    _NiFree_00aa10f0(m_pafControlPoints);
    _NiFree_00aa10f0(m_pasCompactControlPoints);
}
NiObject* __cdecl NiBSplineData_CreateObject() { return new NiBSplineData; }

// Each count is followed by one bulk transfer with the element width,
// not by a second count or a series of individual element reads.
template<class T> static void ReadSplineBlock(NiStream& stream, unsigned& count, T*& values)
{
    FnvStartup::ReadStreamValue(stream, count);
    if (!count)
        return;
    if (count > FnvNif::RemainingBlockBytes(stream) / sizeof(T))
        throw std::length_error("Truncated spline data");
    values = static_cast<T*>(_NiMalloc_00aa1070(count * sizeof(T)));
    if (!values)
        throw std::bad_alloc();
    FnvStartup::ReadStreamBytes(stream, values, count * sizeof(T), sizeof(T));
}

void NiBSplineData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    ReadSplineBlock(stream, m_uiControlPointCount, m_pafControlPoints);
    ReadSplineBlock(stream, m_uiCompactControlPointCount, m_pasCompactControlPoints);
}
void NiBSplineData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiControlPointCount);
    FnvStartup::WriteStreamBytes(stream, m_pafControlPoints, m_uiControlPointCount * sizeof(float), sizeof(float));
    FnvStartup::WriteStreamValue(stream, m_uiCompactControlPointCount);
    FnvStartup::WriteStreamBytes(stream, m_pasCompactControlPoints, m_uiCompactControlPointCount * sizeof(short), sizeof(short));
}

// A51E50 compares the counts, not the individual control point values.
bool NiBSplineData::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    auto* data = static_cast<NiBSplineData*>(other);
    return m_uiControlPointCount == data->m_uiControlPointCount &&
           m_uiCompactControlPointCount == data->m_uiCompactControlPointCount;
}
void NiBSplineData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiControlPointCount", m_uiControlPointCount));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiCompactControlPointCount", m_uiCompactControlPointCount));
}
