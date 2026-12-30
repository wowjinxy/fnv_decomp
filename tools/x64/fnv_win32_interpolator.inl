// 0109A924: non-keyed interpolator. The PC defaults deliberately don't
// modify the result arguments of unsupported channels.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cfloat>
#include <cstddef>
static_assert(sizeof(NiInterpolator) == 0xc && offsetof(NiInterpolator, m_fLastTime) == 8);

const NiRTTI NiInterpolator::ms_RTTI("NiInterpolator", &NiObject::ms_RTTI);
const NiRTTI* NiInterpolator::GetRTTI() const { return &ms_RTTI; }
NiInterpolator::NiInterpolator() : m_fLastTime(-FLT_MAX) {}
NiInterpolator::~NiInterpolator() = default;
void NiInterpolator::LoadBinary(NiStream& stream) { NiObject::LoadBinary(stream); }
void NiInterpolator::ProcessClone(CloningProcess& cloning) { NiObject::ProcessClone(cloning); }

void NiInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

// 00A57020 (ret 12) in all six update slots. 00EE8990 for the six queries.
bool NiInterpolator::UpdateTransform(float, NiObjectNET*, NiQuatTransform&) { return false; }
bool NiInterpolator::UpdateColorA(float, NiObjectNET*, NiColorA&) { return false; }
bool NiInterpolator::UpdatePoint3(float, NiObjectNET*, NiPoint3&) { return false; }
bool NiInterpolator::UpdateQuaternion(float, NiObjectNET*, NiQuaternion&) { return false; }
bool NiInterpolator::UpdateFloat(float, NiObjectNET*, float&) { return false; }
bool NiInterpolator::UpdateBool(float, NiObjectNET*, bool&) { return false; }
bool NiInterpolator::IsBoolValueSupported() const { return false; }
bool NiInterpolator::IsFloatValueSupported() const { return false; }
bool NiInterpolator::IsQuaternionValueSupported() const { return false; }
bool NiInterpolator::IsPoint3ValueSupported() const { return false; }
bool NiInterpolator::IsColorAValueSupported() const { return false; }
bool NiInterpolator::IsTransformValueSupported() const { return false; }
void NiInterpolator::Collapse() {} // 00A29680
void NiInterpolator::SetActiveTimeRange(float, float) {} // 00D070A0
void NiInterpolator::GetInterpolatorTimeRange(float& first, float& last) const
{
    first = last = 0.0f;
}

// 00A57050: slot 52 is called on the clone, not on this.
NiInterpolator* NiInterpolator::CloneForTimeRange(float, float)
{
    auto* clone = static_cast<NiInterpolator*>(NiObject::Clone());
    clone->PrepareForSequence();
    return clone;
}

bool NiInterpolator::ResolveTargetObject(NiAVObjectPalette*) { return true; } // 00AA09D0 ret 4
bool NiInterpolator::PrepareForSequence() { return true; } // 00B606E0
bool NiInterpolator::AlwaysUpdate() const { return false; }
NiBoolInterpolator* NiInterpolator::IsNiBoolInterpolator() const { return nullptr; }
