// PC table 0109A49C. 011A9424 is one position (also used by the
// path and keyed position tracks), not three independently writable globals.
#include "NiBlendPoint3Interpolator.h"
#include "NiStream.h"
#include "NiBinaryStream.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include <cfloat>
#include <cstddef>

static_assert(sizeof(NiBlendPoint3Interpolator) == 0x40 &&
              offsetof(NiBlendPoint3Interpolator, m_kPoint3Value) == 0x30 &&
              offsetof(NiBlendPoint3Interpolator, m_bValidValue) == 0x3c);
extern const NiPoint3 DAT_011a9424 = [] {
    NiPoint3 invalid;
    invalid.x = invalid.y = invalid.z = -FLT_MAX;
    return invalid;
}();

const NiRTTI NiBlendPoint3Interpolator::ms_RTTI("NiBlendPoint3Interpolator", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* NiBlendPoint3Interpolator::GetRTTI() const { return &ms_RTTI; }
bool NiBlendPoint3Interpolator::IsPoint3ValueSupported() const { return true; }

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() : m_kPoint3Value(DAT_011a9424), m_bValidValue(false) {}
NiBlendPoint3Interpolator::NiBlendPoint3Interpolator(bool managed, float threshold, unsigned char count)
    : NiBlendInterpolator(managed, threshold, count), m_kPoint3Value(DAT_011a9424), m_bValidValue(false) {}

NiObject* __cdecl NiBlendPoint3Interpolator_CreateObject() { return new NiBlendPoint3Interpolator; }

NiObject* NiBlendPoint3Interpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBlendPoint3Interpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->m_kPoint3Value = m_kPoint3Value;
    dest->m_bValidValue = m_bValidValue;
    return dest;
}

bool NiBlendPoint3Interpolator::IsEqual(NiObject* object) const
{
    if (!NiBlendInterpolator::IsEqual(object))
        return false;
    const auto& other = static_cast<NiBlendPoint3Interpolator*>(object)->m_kPoint3Value;
    return m_kPoint3Value.x == other.x && m_kPoint3Value.y == other.y && m_kPoint3Value.z == other.z;
}

// A55E60 calls A59BE0. A sentinel payload does not clear an existing valid bit.
void NiBlendPoint3Interpolator::LoadBinary(NiStream& stream)
{
    NiBlendInterpolator::LoadBinary(stream);
    auto& value = m_kPoint3Value;
    for (float& component : value.components)
    {
        auto* in = stream.m_pkIstr;
        unsigned size = sizeof(component);
        in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &component, size, &size, 1);
    }
    if (value.x != DAT_011a9424.x || value.y != DAT_011a9424.y || value.z != DAT_011a9424.z)
        m_bValidValue = true;
}

void NiBlendPoint3Interpolator::SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::SaveBinary(stream);
    for (const float& component : m_kPoint3Value.components)
    {
        auto* out = stream.m_pkOstr;
        unsigned size = sizeof(component);
        out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &component, size, &size, 1);
    }
}

void NiBlendPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, m_kPoint3Value.GetViewerString_00a59af0("m_kPoint3Value"));
}
