// PC 010C0D2C. Pose interpolation is distinct from the legacy timeline.
#include "NiPSysModifierBoolCtlr.h"
#include "NiBoolData.h"
#include "NiBoolTimelineInterpolator.h"
#include "NiBlendBoolInterpolator.h"
#include "NiStream.h"
#include "NiUpdateData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cstddef>
#include <new>
#include <type_traits>

static_assert(std::is_abstract_v<NiPSysModifierBoolCtlr>);
static_assert(sizeof(NiPSysModifierBoolCtlr) == 0x40);
static_assert(offsetof(NiPSysModifierBoolCtlr, m_spInterpolator) == 0x34);
static_assert(offsetof(NiPSysModifierBoolCtlr, m_kModifierName) == 0x38);
static_assert(offsetof(NiPSysModifierBoolCtlr, m_pkModifier) == 0x3c);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);
static_assert(sizeof(NiBoolInterpolator) == 0x18);
static_assert(sizeof(NiBoolTimelineInterpolator) == 0x20);
static_assert(sizeof(NiBlendBoolInterpolator) == 0x34);

const NiRTTI NiPSysModifierBoolCtlr::ms_RTTI("NiPSysModifierBoolCtlr", &NiPSysModifierCtlr::ms_RTTI);
const NiRTTI* NiPSysModifierBoolCtlr::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00c32b60
NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr() throw() { m_pkModifier = nullptr; }

// A4FBD0, also reached by the C29E80 forwarding thunk.
void NiPSysModifierBoolCtlr::LoadBinary(NiStream& stream)
{
    NiPSysModifierCtlr::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

// @fnv 0x00c32bf0
void NiPSysModifierBoolCtlr::LinkObject(NiStream& stream)
{
    NiPSysModifierCtlr::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068) {
        auto* data = static_cast<NiBoolData*>(stream.GetLoadedObject());
        void* buffer = NiMemObject::operator new(sizeof(NiBoolTimelineInterpolator));
        m_spInterpolator = buffer ? ::new (buffer) NiBoolTimelineInterpolator(data) : nullptr;
    }
}

// @fnv 0x00c32b80
NiInterpolator* NiPSysModifierBoolCtlr::GetInterpolatorAtIndex(unsigned short)
{
    bool value;
    GetValue(&value);
    void* buffer = NiMemObject::operator new(sizeof(NiBoolInterpolator));
    return buffer ? ::new (buffer) NiBoolInterpolator(value) : nullptr;
}

// @fnv 0x00c32c70
void NiPSysModifierBoolCtlr::SetInterpolatorForTarget(NiInterpolator* interp, unsigned short)
{
    auto* pose = interp ? static_cast<NiBoolInterpolator*>(interp->DynamicCast(&NiBoolInterpolator::ms_RTTI)) : nullptr;
    bool value;
    GetValue(&value);
    pose->SetPoseValue(value);
}

// A57750 uses the first flag and ignores the second.
NiBlendInterpolator* NiPSysModifierBoolCtlr::GetBlendInterpolator(
    unsigned short, bool manager, bool, float threshold, unsigned char size)
{
    void* buffer = NiMemObject::operator new(sizeof(NiBlendBoolInterpolator));
    return buffer ? ::new (buffer) NiBlendBoolInterpolator(manager, threshold, size) : nullptr;
}

// @fnv 0x00c32bc0
bool NiPSysModifierBoolCtlr::ControlsTransform(NiInterpolator* interp, unsigned short) const
{
    return interp->IsBoolValueSupported();
}

extern const float NiInterpController_INVALID_TIME;

// @fnv 0x00c32cb0
void NiPSysModifierBoolCtlr::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.GetTime()) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;
    bool value;
    if (m_spInterpolator.m_pObject &&
        m_spInterpolator.m_pObject->UpdateBool(m_fScaledTime, m_pkTarget, value))
        SetTargetValue(value);
}

// @fnv 0x00c32d30
void NiPSysModifierBoolCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifierCtlr::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
