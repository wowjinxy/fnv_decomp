// PC 010C0E44; see x86_particle_float. C31260 initializes the fixed
// string through its normal constructor, then clears the borrowed target.
#include "fnv_win32_particle_float.h"
#include "fnv_win32_particle_types.h"
#include "NiParticleSystem.h"
#include "NiPSysEmitter.h"
#include "NiPSysFieldModifier.h"
#include "NiFloatInterpolator.h"
#include "NiBlendFloatInterpolator.h"
#include "NiStream.h"
#include "NiUpdateData.h"
#include <cstddef>
#include <type_traits>

static_assert(std::is_abstract_v<NiPSysModifierFloatCtlr>);
static_assert(sizeof(NiPSysModifierFloatCtlr) == 0x40);
static_assert(offsetof(NiPSysModifierFloatCtlr, m_spInterpolator) == 0x34);
static_assert(offsetof(NiPSysModifierFloatCtlr, m_kModifierName) == 0x38);
static_assert(offsetof(NiPSysModifierFloatCtlr, m_pkModifier) == 0x3c);
static_assert(offsetof(NiPSysEmitter, m_fSpeed) == 0x18);
static_assert(offsetof(NiPSysEmitter, m_fDeclination) == 0x20);
static_assert(offsetof(NiPSysEmitter, m_fPlanarAngle) == 0x28);
static_assert(offsetof(NiPSysEmitter, m_fInitialRadius) == 0x40);
static_assert(offsetof(NiPSysEmitter, m_fLifeSpan) == 0x48);
static_assert(offsetof(NiPSysFieldModifier, m_fMagnitude) == 0x1c);
static_assert(offsetof(NiPSysFieldModifier, m_fAttenuation) == 0x20);
static_assert(offsetof(NiPSysFieldModifier, m_fMaxDistance) == 0x28);
static_assert(offsetof(NiPSysFieldModifier, m_fMaxDistanceSqr) == 0x2c);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);

namespace FnvParticleFloat {
const NiRTTI& Air()      { return FnvParticleTypes::airField; }
const NiRTTI& Field()    { return FnvParticleTypes::field; }
const NiRTTI& Gravity()  { return FnvParticleTypes::gravity; }
const NiRTTI& Rotation() { return FnvParticleTypes::rotation; }
const NiRTTI& Emitter()  { return NiPSysEmitter::ms_RTTI; }
}

const NiRTTI NiPSysModifierFloatCtlr::ms_RTTI("NiPSysModifierFloatCtlr", &NiPSysModifierCtlr::ms_RTTI);
const NiRTTI* NiPSysModifierFloatCtlr::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00c32d80
NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr() { m_pkModifier = nullptr; }
NiPSysModifierFloatCtlr::~NiPSysModifierFloatCtlr() = default;

// C32DE0 -> C312F0. The cached modifier is rebound by ProcessClone.
void NiPSysModifierCtlr::CopyMemberData(NiPSysModifierCtlr* copy, CloningProcess& process)
{
    NiSingleInterpController::CopyMemberData(copy, process);
    auto name = m_kModifierName.m_kHandle;
    if (name != copy->m_kModifierName.m_kHandle) {
        NiGlobalStringTable::IncRefCount(name);
        NiGlobalStringTable::DecRefCount(copy->m_kModifierName.m_kHandle);
        copy->m_kModifierName.m_kHandle = name;
    }
}

bool NiPSysModifierFloatCtlr::AcceptsModifier(NiObjectNET* candidate, const NiRTTI& expected) const
{
    if (!NiPSysModifierCtlr::TargetIsRequired(candidate))
        return false;
    auto* modifier = static_cast<NiParticleSystem*>(candidate)->GetModifier(m_kModifierName);
    return modifier && modifier->IsKindOfType(&expected);
}

// A4FBD0 / C32E10: only old streams hold a separate float-data link.
void NiPSysModifierFloatCtlr::LoadBinary(NiStream& stream)
{
    NiPSysModifierCtlr::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

void NiPSysModifierFloatCtlr::LinkObject(NiStream& stream)
{
    NiPSysModifierCtlr::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068) {
        auto* data = static_cast<NiFloatData*>(stream.GetLoadedObject());
        void* storage = NiMemObject::operator new(sizeof(NiFloatInterpolator));
        m_spInterpolator = storage ? ::new (storage) NiFloatInterpolator(data) : nullptr;
    }
}

// C32DA0 and C32E90 both read the current modifier through slot F0.
NiInterpolator* NiPSysModifierFloatCtlr::GetInterpolatorAtIndex(unsigned short)
{
    float value;
    GetValue(&value);
    void* storage = NiMemObject::operator new(sizeof(NiFloatInterpolator));
    return storage ? ::new (storage) NiFloatInterpolator(value) : nullptr;
}

void NiPSysModifierFloatCtlr::SetInterpolatorForTarget(NiInterpolator* interp, unsigned short)
{
    auto* pose = interp && interp->IsKindOfType(&NiFloatInterpolator::ms_RTTI)
        ? static_cast<NiFloatInterpolator*>(interp) : nullptr;
    float value;
    GetValue(&value);
    pose->SetFloatValue(value);
}

// A411C0 and A3A710 are also used by NiFloatInterpController.
NiBlendInterpolator* NiPSysModifierFloatCtlr::GetBlendInterpolator(
    unsigned short, bool manager, bool, float threshold, unsigned char size)
{
    return new NiBlendFloatInterpolator(manager, threshold, size);
}

bool NiPSysModifierFloatCtlr::ControlsTransform(NiInterpolator* interp, unsigned short) const
{
    return interp->IsFloatValueSupported();
}

extern const float NiInterpController_INVALID_TIME;

// @fnv 0x00c32ee0
void NiPSysModifierFloatCtlr::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.GetTime()) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;
    float value;
    if (m_spInterpolator.m_pObject &&
        m_spInterpolator.m_pObject->UpdateFloat(m_fScaledTime, m_pkTarget, value))
        SetTargetVal61(value);
}

// @fnv 0x00c32f60
void NiPSysModifierFloatCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifierCtlr::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
