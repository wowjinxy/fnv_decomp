// A55470: a rotation, not an RGBA value despite the folded four-float reader.
#include "NiBlendQuaternionInterpolator.h"
#include "NiStream.h"
#include "NiBinaryStream.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_equal_four.h"
#include <initializer_list>
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
static_assert(sizeof(NiBlendQuaternionInterpolator) == 0x40);
const NiRTTI NiBlendQuaternionInterpolator::ms_RTTI("NiBlendQuaternionInterpolator", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* NiBlendQuaternionInterpolator::GetRTTI() const { return &ms_RTTI; }
bool NiBlendQuaternionInterpolator::IsQuaternionValueSupported() const { return true; }
NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator() : m_kQuaternionValue(DAT_011f4208) {}
NiObject* __cdecl NiBlendQuaternionInterpolator_CreateObject() { return new NiBlendQuaternionInterpolator; }

NiObject* NiBlendQuaternionInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBlendQuaternionInterpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->m_kQuaternionValue = m_kQuaternionValue;
    return dest;
}

bool NiBlendQuaternionInterpolator::IsEqual(NiObject* other) const
{
    return NiBlendInterpolator::IsEqual(other) &&
           FnvScene::EqualFour(m_kQuaternionValue, static_cast<NiBlendQuaternionInterpolator*>(other)->m_kQuaternionValue);
}

void NiBlendQuaternionInterpolator::LoadBinary(NiStream& stream)
{
    NiBlendInterpolator::LoadBinary(stream);
    auto& q = m_kQuaternionValue;
    for (auto* component : {&q.m_fW, &q.m_fX, &q.m_fY, &q.m_fZ})
    {
        auto* in = stream.m_pkIstr;
        unsigned size = sizeof(float);
        in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, component, size, &size, 1);
    }
}

void NiBlendQuaternionInterpolator::SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::SaveBinary(stream);
    m_kQuaternionValue.SaveBinary(&stream);
}

void NiBlendQuaternionInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    char prefix[] = "m_kQuaternionValue";
    AppendViewerString(*strings, m_kQuaternionValue.GetViewerString(prefix));
}

// A555C0 also resets the cache when a managed single child has no sample time.
bool NiBlendQuaternionInterpolator::UpdateSingle(float time, NiObjectNET* target, NiQuaternion& value)
{
    if (m_uFlags & 1)
        time = m_fSingleTime;
    if (time == INVALID_TIME || !m_pkSingleInterpolator->UpdateQuaternion(time, target, m_kQuaternionValue))
    {
        value = DAT_011f4208;
        m_kQuaternionValue = value;
        return false;
    }
    value = m_kQuaternionValue;
    return true;
}

bool NiBlendQuaternionInterpolator::UpdateQuaternion(float time, NiObjectNET* target, NiQuaternion& value)
{
    bool updated = false;
    if (m_ucInterpCount == 1)
        updated = UpdateSingle(time, target, value);
    else if (m_ucInterpCount)
    {
        NormalizeWeights();
        updated = BlendValues(time, target, value);
    }
    m_fLastTime = time;
    return updated;
}
