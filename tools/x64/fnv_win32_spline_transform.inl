// PC 0109957C, A4FFF0. NiQuatTransform's native constructor supplies all eight invalid words.
#include "NiBSplineTransformInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_win32_transform_channels.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiBSplineTransformInterpolator) == 0x48);
static_assert(offsetof(NiBSplineTransformInterpolator, m_kTransformValue) == 0x1c &&
              offsetof(NiBSplineTransformInterpolator, m_kTransCPHandle) == 0x3c &&
              offsetof(NiBSplineTransformInterpolator, m_kRotCPHandle) == 0x40 &&
              offsetof(NiBSplineTransformInterpolator, m_kScaleCPHandle) == 0x44);

const NiRTTI NiBSplineTransformInterpolator::ms_RTTI("NiBSplineTransformInterpolator", &NiBSplineInterpolator::ms_RTTI);
const NiRTTI* NiBSplineTransformInterpolator::GetRTTI() const { return &ms_RTTI; }
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* data, unsigned translation,
    unsigned rotation, unsigned scale, NiBSplineBasisData* basis)
    : NiBSplineInterpolator(data, basis), m_kTransCPHandle(translation), m_kRotCPHandle(rotation),
      m_kScaleCPHandle(scale) {}
NiObject* __cdecl NiBSplineTransformInterpolator_CreateObject() { return new NiBSplineTransformInterpolator; }

bool NiBSplineTransformInterpolator::UpdateTransform(float time, NiObjectNET*, NiQuatTransform& out)
{
    return SampleTransform(time, out, nullptr);
}

// A50200 and A50F60. Each compact channel has its own offset and half range.
bool NiBSplineTransformInterpolator::SampleTransform(float time, NiQuatTransform& out, const float* ranges)
{
    auto& cached = m_kTransformValue;
    const bool changed = time != m_fLastTime;
    if (changed)
    {
        const float normalized = (time - m_fStartTime) / (m_fEndTime - m_fStartTime);
        float values[4];
        auto sample = [&](unsigned handle, unsigned dim, unsigned channel) {
            auto* data = m_spData.m_pObject;
            auto* basis = m_spBasisData.m_pObject;
            if (ranges)
                data->CalculateSplineValue(normalized, values, dim, basis, handle,
                                           ranges[2 * channel], ranges[2 * channel + 1]);
            else
                data->CalculateSplineValue(normalized, values, dim, basis, handle);
        };
        if (m_kTransCPHandle != 0xffff)
        {
            sample(m_kTransCPHandle, 3, 0);
            cached.m_kTranslate = values[0];
            cached.y = values[1];
            cached.z = values[2];
        }
        if (m_kRotCPHandle != 0xffff)
        {
            sample(m_kRotCPHandle, 4, 1);
            NiQuaternion rotation(values[0], values[1], values[2], values[3]);
            rotation.FastNormalize();
            TransformChannels::Store(cached, rotation);
        }
        if (m_kScaleCPHandle != 0xffff)
        {
            sample(m_kScaleCPHandle, 1, 2);
            cached.m_fScale = values[0];
        }
    }
    if (&out != &cached)
        std::memcpy(&out, &cached, sizeof(out));
    if (cached.IsInvalid())
        return false;
    if (changed)
        m_fLastTime = time;
    return true;
}

void NiBSplineTransformInterpolator::CopyTransformMembers(NiBSplineTransformInterpolator* dest, CloningProcess& process)
{
    NiBSplineInterpolator_CopyMembers(dest, process);
    if (dest != this)
        std::memcpy(&dest->m_kTransformValue, &m_kTransformValue, sizeof(m_kTransformValue));
    dest->m_kTransCPHandle = m_kTransCPHandle;
    dest->m_kRotCPHandle = m_kRotCPHandle;
    dest->m_kScaleCPHandle = m_kScaleCPHandle;
}

NiObject* NiBSplineTransformInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineTransformInterpolator;
    CopyTransformMembers(dest, process);
    return dest;
}

void NiBSplineTransformInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::LoadBinary(stream);
    m_kTransformValue.LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_kTransCPHandle);
    FnvStartup::ReadStreamValue(stream, m_kRotCPHandle);
    FnvStartup::ReadStreamValue(stream, m_kScaleCPHandle);
}

void NiBSplineTransformInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::SaveBinary(stream);
    m_kTransformValue.SaveBinary(&stream);
    FnvStartup::WriteStreamValue(stream, m_kTransCPHandle);
    FnvStartup::WriteStreamValue(stream, m_kRotCPHandle);
    FnvStartup::WriteStreamValue(stream, m_kScaleCPHandle);
}

bool NiBSplineTransformInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineInterpolator::IsEqual(object))
        return false;
    const auto* other = static_cast<NiBSplineTransformInterpolator*>(object);
    const auto& a = m_kTransformValue;
    const auto& b = other->m_kTransformValue;
    return a.m_kTranslate == b.m_kTranslate && a.y == b.y && a.z == b.z &&
           a.m_kRotate == b.m_kRotate && a.qy == b.qy && a.qz == b.qz && a.qw == b.qw &&
           a.m_fScale == b.m_fScale && m_kTransCPHandle == other->m_kTransCPHandle &&
           m_kRotCPHandle == other->m_kRotCPHandle && m_kScaleCPHandle == other->m_kScaleCPHandle;
}

void NiBSplineTransformInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    m_kTransformValue.GetViewerStrings(strings);
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kTransCPHandle", m_kTransCPHandle));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kRotCPHandle", m_kRotCPHandle));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kScaleCPHandle", m_kScaleCPHandle));
}
