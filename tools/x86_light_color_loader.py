"""Native Win32 Point3 slots and NiLightColorController, tables 0109AD74/01098DD4."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import edit

POINT3 = '''#include "fnv_win32_light_controller_types.h"
#include "NiPoint3InterpController.h"
#include "NiBlendPoint3Interpolator.h"
#include "NiPoint3Interpolator.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(NiPoint3InterpController) == 0x38);
static_assert(sizeof(NiPoint3Interpolator) == 0x20);
static_assert(sizeof(NiBlendPoint3Interpolator) == 0x40);

// 00A57CA0, 00A57D10. The streaming slots forward to the single controller.
const NiRTTI* NiPoint3InterpController::GetRTTI() const
{
    return &FnvControllerTypes::Point3;
}

void NiPoint3InterpController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Point3.m_pcName));
}

// 00A57C20 reads the concrete target (slot 59) before allocating the pose.
NiInterpolator* NiPoint3InterpController::GetInterpolatorAtIndex(unsigned short)
{
    NiPoint3 value;
    GetPoint3Value(value);
    void* p = NiMemObject::operator new(sizeof(NiPoint3Interpolator));
    return p ? ::new (p) NiPoint3Interpolator(value) : nullptr;
}

// 00A57CB0: the caller supplies a compatible pose interpolator.
void NiPoint3InterpController::SetInterpolatorForTarget(NiInterpolator* interpolator, unsigned short)
{
    auto* pose = interpolator ? static_cast<NiPoint3Interpolator*>(
        interpolator->DynamicCast(&NiPoint3Interpolator::ms_RTTI)) : nullptr;
    NiPoint3 value;
    GetPoint3Value(value);
    pose->SetPoseValue(value);
}

// 00A4EAA0/00A4EAD0 also occur on the unrelated floats extra data controller.
NiBlendInterpolator* NiPoint3InterpController::GetBlendInterpolator(
    unsigned short, bool manager, bool, float threshold, unsigned char size)
{
    return new NiBlendPoint3Interpolator(manager, threshold, size);
}

bool NiPoint3InterpController::ControlsTransform(NiInterpolator* value, unsigned short) const
{
    return value->IsPoint3ValueSupported();
}
'''

COLOR = '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiLightColorController.h"
#include "NiPoint3Interpolator.h"
#include "NiPosData.h"
#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_controller_types.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_light_types.h"
#include "fnv_light_rgb.h"
#include <cstddef>
#include <new>

static_assert(offsetof(NiLight, m_kAmb) == 0xc8);
static_assert(offsetof(NiLight, m_kDiff) == 0xd4);
static_assert(offsetof(NiLightColorController, m_spInterpolator) == 0x34);
extern const float NiInterpController_INVALID_TIME;
extern NiColor DAT_011f4998;

// 00A4D200, 00A4D500 and 00A4D4B0. 00A57C80 is the implicit base constructor.
const NiRTTI* NiLightColorController::GetRTTI() const
{
    return &FnvControllerTypes::Color;
}

NiObject* __cdecl NiLightColorController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiLightColorController));
    return p ? ::new (p) NiLightColorController : nullptr;
}

NiObject* NiLightColorController::MakeClone(CloningProcess& kCloning)
{
    auto* pkObject = static_cast<NiLightColorController*>(NiLightColorController_CreateObject());
    NiSingleInterpController::CopyMemberData(pkObject, kCloning);
    pkObject->m_usLightFlags = m_usLightFlags;
    return pkObject;
}

void NiLightColorController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPoint3InterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Color.m_pcName));
}

// 00A4D150, 00A4D1B0, 00A4D1D0, 00A4D210.
void NiLightColorController::GetPoint3Value(NiPoint3& value)
{
    if (auto* light = static_cast<NiLight*>(m_pkTarget))
    {
        const auto& color = (m_usLightFlags & 1) ? light->m_kAmb : light->m_kDiff;
        value.x = color.r;
        value.y = color.g;
        value.z = color.b;
    }
}

const char* NiLightColorController::GetControllerID() const
{
    return (m_usLightFlags & 1) ? "Ambient" : "Diffuse";
}

bool NiLightColorController::IsEqual(NiObject* object) const
{
    if (!NiSingleInterpController::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiLightColorController*>(object);
    return ((other->m_usLightFlags ^ m_usLightFlags) & 1) == 0;
}

bool NiLightColorController::TargetIsRequired(NiObjectNET* candidate) const
{
    for (auto* type = candidate ? candidate->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &FnvLightTypes::Light)
            return true;
    return false;
}

bool NiLightColorController::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

void NiLightColorController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_usLightFlags = (stream.m_usNiTimeControllerFlags >> 5) & 0x3f;
    else
        FnvStartup::ReadStreamValue(stream, m_usLightFlags);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

void NiLightColorController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usLightFlags);
}

// 00A4D3A0 holds the loaded data until *after* the new interpolator collapses.
void NiLightColorController::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
    {
        NiPointer<NiPosData> data(static_cast<NiPosData*>(stream.GetLoadedObject()));
        m_spInterpolator = new NiPoint3Interpolator(data.m_pObject);
        m_spInterpolator.m_pObject->Collapse();
    }
}

// 00A4D240. Sampling may change the target. Both setters run, in order.
void NiLightColorController::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.fTime) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;

    NiPoint3 value;
    if (!m_spInterpolator.m_pObject ||
        !m_spInterpolator.m_pObject->UpdatePoint3(m_fScaledTime, m_pkTarget, value))
        return;
    for (float& channel : value.components)
    {
        if (channel < 0.0f)
            channel = 0.0f;
        else if (channel > 1.0f)
            channel = 1.0f;
    }
    if (!m_pkTarget)
        return;
    auto* light = static_cast<NiLight*>(m_pkTarget->DynamicCast(&FnvLightTypes::Light));
    const auto color = FnvLightRGB(value);
    if (m_usLightFlags & 1)
    {
        light->SetAmbientColor(color);
        light->SetDiffuseColor(DAT_011f4998);
    }
    else
    {
        light->SetAmbientColor(DAT_011f4998);
        light->SetDiffuseColor(color);
    }
}
'''


def light_color_loader(text, path):
    if path == 'include/NiPoint3InterpController.h':
        text = edit(text, 'class NiPoint3InterpController :', 'class NiPoint3;\nclass NiPoint3InterpController :')
        return edit(text, '    virtual void vf59();', '''    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Update(NiUpdateData&) override = 0;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override;
    bool TargetIsRequired(NiObjectNET*) const override = 0;
    virtual void GetPoint3Value(NiPoint3&) = 0;''')
    if path == 'include/NiLightColorController.h':
        text = edit(text, 'size 0x3c (here 0x38)', 'size 0x3c')
        return edit(text, 'public:\n};', '''public:
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void Update(NiUpdateData&) override;
    const char* GetControllerID() const override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void GetPoint3Value(NiPoint3&) override;

    unsigned short m_usLightFlags = 0;
};
static_assert(sizeof(NiLightColorController) == 0x3c);
static_assert(offsetof(NiLightColorController, m_usLightFlags) == 0x38);''')
    if path == SDM:
        text = edit(text, 'void NiLightColorController_CreateObject();',
                    'NiObject* __cdecl NiLightColorController_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz37, NiLightColorController_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz37, NiLightColorController_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz37);', 'NiStream::UnregisterObjectLoader(s_sz37);')
    if path == ANIM + 'nipoint3interpcontroller.cpp':
        check_functions(text, 'a57c20 a57ca0 a57cb0 a57d10')
        return POINT3
    if path == ANIM + 'nilightcolorcontroller.cpp':
        check_functions(text, 'a461c0 a4d1b0 a4d200 a4d500 a4d150 a4d1d0 a4d210 a4d460 a4d4b0 '
                              'a4d5a0 a4b840 a4d3a0 a4d240 a57c80 a4d530')
        return COLOR
    return text
