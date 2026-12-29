#include "NiRTTI.h"
#include "NiViewerStrings.h"

// FBA730: the parent at 011F5F34 is NiFogProperty, not NiProperty.
const NiRTTI BSFogProperty::ms_RTTI("BSFogProperty", &NiFogProperty::ms_RTTI);
const NiRTTI* BSFogProperty::GetRTTI() const { return &ms_RTTI; }
BSFogProperty::~BSFogProperty() = default;

// @fnv 0x00bb8140
void BSFogProperty::SetDepthParams(float depth)
{
    // 010B9E30 is the double representation of the rounded single 0.83f.
    nearDepth = static_cast<float>((1.0 - double(depth) * double(0.83f)) * 163840.0);
    fEndDistance = 163840.0f;
}

// @fnv 0x00bb8180
BSFogProperty::BSFogProperty() : waterColor(0, 0, 0)
{
    SetDepthParams(m_fDepth);
    kPlane.m_kNormal = kPlane.y = kPlane.z = kPlane.m_fConstant = 0.0f;
    density = 1.0f;
    // The water distances, falloff and height are not written here.
}

// @fnv 0x00bb8280
NiObject* BSFogProperty::MakeClone(CloningProcess& process)
{
    auto* copy = new BSFogProperty();
    CopyFogMembers(copy, process);
    return copy;
}

// @fnv 0x00bb8300
void BSFogProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiFogProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("fog start distance", nearDepth));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("fog end distance", fEndDistance));
}
