// Win32 0109687C. Both NiKeyframeController and NiTransformController
// stream keys load this concrete controller, not two distinct classes.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiTransformController.h"
#include "NiTransformInterpolator.h"
#include "NiTransformData.h"
#include "NiBlendAccumTransformInterpolator.h"
#include "NiBlendTransformInterpolator.h"
#include "NiAVObject.h"
#include "NiUpdateData.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_controller_types.h"
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <new>

extern const float NiInterpController_INVALID_TIME;

static_assert(sizeof(NiTransformController) == 0x38);
static_assert(offsetof(NiTransformController, m_fScaledTime) == 0x28);
static_assert(offsetof(NiTransformController, m_pkTarget) == 0x2c);
static_assert(offsetof(NiTransformController, m_spInterpolator) == 0x34);
static_assert(sizeof(NiTransformInterpolator) == 0x48);
static_assert(sizeof(NiBlendTransformInterpolator) == 0x30);
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 0x58);
static_assert(sizeof(NiQuatTransform) == 0x20 && offsetof(NiQuatTransform, qy) == 0x10);
static_assert(offsetof(NiAVObject, m_kLocal.m_Rotate) == 0x34 &&
              offsetof(NiAVObject, m_kLocal.m_Translate) == 0x58 &&
              offsetof(NiAVObject, m_kLocal.m_fScale) == 0x64);

// FB4B20 / A36580
const NiRTTI NiTransformController::ms_RTTI("NiTransformController", &FnvControllerTypes::Single);
const NiRTTI* NiTransformController::GetRTTI() const { return &ms_RTTI; }

NiTransformController::NiTransformController() = default;
NiTransformController::~NiTransformController() = default;

// A36190. Below this version the extra link is to keyframe data.
void NiTransformController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0A010068)
        stream.ReadLinkID();
}

void NiTransformController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

bool NiTransformController::TargetIsRequired(NiObjectNET* target) const
{
    return IsTargetOfType(target);
}

bool NiTransformController::ControlsTransform(NiInterpolator* input, unsigned short) const
{
    return input->IsTransformValueSupported();
}

// A36620. Index unused; the third argument selects the accumulated variant.
NiBlendInterpolator* NiTransformController::GetBlendInterpolator(
    unsigned short, bool managed, bool accumulate, float threshold, unsigned char size)
{
    if (accumulate)
    {
        void* p = NiMemObject::operator new(sizeof(NiBlendAccumTransformInterpolator));
        return p ? ::new (p) NiBlendAccumTransformInterpolator(managed, threshold, size) : nullptr;
    }
    void* p = NiMemObject::operator new(sizeof(NiBlendTransformInterpolator));
    return p ? ::new (p) NiBlendTransformInterpolator(managed, threshold, size) : nullptr;
}

// A36100 / A36590 read the local (not world) transform. The packed
// quaternion fields in NiQuatTransform run W,X,Y,Z starting at m_kRotate.
static NiQuatTransform LocalPose(const NiObjectNET* target)
{
    const auto& local = static_cast<const NiAVObject*>(target)->m_kLocal;
    NiQuaternion q(1, 0, 0, 0);
    q.FromRotationMatrix(local.m_Rotate);
    NiQuatTransform value;
    value.m_kTranslate = local.m_Translate.x;
    value.y = local.m_Translate.y;
    value.z = local.m_Translate.z;
    value.m_kRotate = q.m_fW;
    value.qy = q.m_fX;
    value.qz = q.m_fY;
    value.qw = q.m_fZ;
    value.m_fScale = local.m_fScale;
    return value;
}

NiInterpolator* NiTransformController::GetInterpolatorAtIndex(unsigned short)
{
    auto value = LocalPose(m_pkTarget);
    void* p = NiMemObject::operator new(sizeof(NiTransformInterpolator));
    return p ? ::new (p) NiTransformInterpolator(value) : nullptr;
}

void NiTransformController::SetInterpolatorForTarget(NiInterpolator* input, unsigned short)
{
    auto* pose = input ? static_cast<NiTransformInterpolator*>(
        input->DynamicCast(&NiTransformInterpolator::ms_RTTI)) : nullptr;
    pose->SetPoseValue(LocalPose(m_pkTarget));
}

// A364B0. An invalid component leaves both its value and track intact.
// Replace only the tracks that the new pose supersedes, in PC order.
void NiTransformInterpolator::SetPoseValue(NiQuatTransform value)
{
    auto& output = m_kTransformValue;
    if (value.qy != -FLT_MAX)
    {
        output.m_kRotate = value.m_kRotate;
        output.qy = value.qy;
        output.qz = value.qz;
        output.qw = value.qw;
        if (m_spData.m_pObject)
            m_spData.m_pObject->ReplaceRotAnim(nullptr, 0, NiAnimationKey::KeyType{});
    }
    if (value.m_fScale != -FLT_MAX)
    {
        output.m_fScale = value.m_fScale;
        if (m_spData.m_pObject)
            m_spData.m_pObject->ReplaceScaleAnim(nullptr, 0, NiAnimationKey::KeyType{});
    }
    if (value.m_kTranslate != -FLT_MAX)
    {
        output.m_kTranslate = value.m_kTranslate;
        output.y = value.y;
        output.z = value.z;
        if (m_spData.m_pObject)
            m_spData.m_pObject->ReplacePosAnim(nullptr, 0, NiAnimationKey::KeyType{});
    }
}

// A36680: AlwaysUpdate may replace the interpolator; UpdateTransform
// may change the target. Re-read each member after the corresponding call.
void NiTransformController::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.fTime) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;
    if (!m_spInterpolator.m_pObject)
        return;

    NiQuatTransform value;
    if (!m_spInterpolator.m_pObject->UpdateTransform(m_fScaledTime, m_pkTarget, value))
        return;
    auto& local = static_cast<NiAVObject*>(m_pkTarget)->m_kLocal;
    if (value.m_kTranslate != -FLT_MAX)
    {
        local.m_Translate.x = value.m_kTranslate;
        local.m_Translate.y = value.y;
        local.m_Translate.z = value.z;
    }
    if (value.qy != -FLT_MAX)
        NiQuaternion(value.m_kRotate, value.qy, value.qz, value.qw).ToRotationMatrix(local.m_Rotate);
    if (value.m_fScale != -FLT_MAX)
        local.m_fScale = std::fabs(value.m_fScale);
}
