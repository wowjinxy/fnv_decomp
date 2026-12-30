// PC 0109750C: a plain transform blend stores no extra state.
#include "fnv_win32_transform_channels.h"
#include "NiRTTI.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"

static_assert(sizeof(NiBlendTransformInterpolator) == 0x30);
const NiRTTI NiBlendTransformInterpolator::ms_RTTI("NiBlendTransformInterpolator", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* NiBlendTransformInterpolator::GetRTTI() const { return &ms_RTTI; }
bool NiBlendTransformInterpolator::IsTransformValueSupported() const { return true; }
NiBlendTransformInterpolator::NiBlendTransformInterpolator() = default;
NiBlendTransformInterpolator::NiBlendTransformInterpolator(bool managed, float threshold, unsigned char count)
    : NiBlendInterpolator(managed, threshold, count) {}

NiObject* __cdecl NiBlendTransformInterpolator_CreateObject() { return new NiBlendTransformInterpolator; }

NiObject* NiBlendTransformInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBlendTransformInterpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    return dest;
}

// A40AB0 consumes an obsolete transform. Modern loads and all saves
// include only the parent state.
void NiBlendTransformInterpolator::LoadBinary(NiStream& stream)
{
    NiBlendInterpolator::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a01006e)
    {
        NiQuatTransform obsolete;
        obsolete.LoadBinary(stream);
    }
}

void NiBlendTransformInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

// A40C10. Unlike the rotation-only blend, this accumulates rotations
// without normalizing each step. Translation and scale lose weight
// independently if the child has only some of its channels.
bool NiBlendTransformInterpolator::BlendValues(float time, NiObjectNET* target, NiQuatTransform& out)
{
    float translationWeight = 1.f, scaleWeight = 1.f;
    float x = 0.f, y = 0.f, z = 0.f, scale = 0.f;
    NiQuaternion rotation(0.f, 0.f, 0.f, 0.f); // 011F49EC is zero, not identity.
    bool hasTranslation = false, hasRotation = false, hasScale = false;
    for (unsigned i = 0; i < m_ucArraySize; ++i)
    {
        auto& item = m_pkInterpArray[i];
        auto* child = item.m_spControllerInterpolator.m_pObject;
        if (!child || !(item.m_fNormalizedWeight > 0.f))
            continue;
        const float updateTime = (m_uFlags & 1) ? item.m_fLastEvaluationTime : time;
        NiQuatTransform value;
        if (updateTime == INVALID_TIME || !child->UpdateTransform(updateTime, target, value))
        {
            translationWeight -= item.m_fNormalizedWeight;
            scaleWeight -= item.m_fNormalizedWeight;
            continue;
        }
        const float weight = item.m_fNormalizedWeight;
        if (value.m_kTranslate != -FLT_MAX)
        {
            x += weight * value.m_kTranslate;
            y += weight * value.y;
            z += weight * value.z;
            hasTranslation = true;
        }
        else
            translationWeight -= weight;
        if (value.qy != -FLT_MAX)
        {
            const auto q = TransformChannels::Rotation(value);
            float factor = weight;
            if (hasRotation)
            {
                double dot = rotation.m_fX * q.m_fX;
                dot += rotation.m_fW * q.m_fW;
                dot += rotation.m_fY * q.m_fY;
                dot += rotation.m_fZ * q.m_fZ;
                if (static_cast<float>(dot) < 0.f)
                    factor = -factor;
            }
            rotation.m_fW += q.m_fW * factor;
            rotation.m_fX += q.m_fX * factor;
            rotation.m_fY += q.m_fY * factor;
            rotation.m_fZ += q.m_fZ * factor;
            hasRotation = true;
        }
        if (value.m_fScale != -FLT_MAX)
        {
            scale += weight * value.m_fScale;
            hasScale = true;
        }
        else
            scaleWeight -= weight;
    }
    TransformChannels::Invalidate(out);
    if (hasTranslation && translationWeight != 0.f)
    {
        const float inverse = 1.f / translationWeight;
        out.m_kTranslate = x * inverse;
        out.y = y * inverse;
        out.z = z * inverse;
    }
    if (hasRotation)
    {
        rotation.MakeUnitLength();
        TransformChannels::Store(out, rotation);
    }
    if (hasScale && !(scaleWeight < 0.0001))
        out.m_fScale = scale / scaleWeight;
    return !out.IsInvalid();
}
