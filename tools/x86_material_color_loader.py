"""Win32 01098A14 material color controller. Distinct from light colors."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit

MATERIAL = '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiMaterialColorController.h"
#include "NiMaterialProperty.h"
#include "NiPoint3Interpolator.h"
#include "NiPosData.h"
#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_controller_types.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiMaterialColorController) == 0x3c);
static_assert(offsetof(NiMaterialColorController, m_uiObjectFlags) == 8);
static_assert(offsetof(NiMaterialColorController, m_usMaterialFlags) == 0x38);
static_assert(offsetof(NiMaterialProperty, m_spec) == 0x1c);
static_assert(offsetof(NiMaterialProperty, m_emit) == 0x28);
static_assert(offsetof(NiMaterialProperty, m_external_emit) == 0x34);
static_assert(offsetof(NiMaterialProperty, m_uiRevID) == 0x44);

extern NiColor DAT_011f4998;
extern const float NiInterpController_INVALID_TIME;

// 00FB5060: 011F3F88 -> 011F4238. 00A4B570, 00A4B790, 00A4B740.
const NiRTTI NiMaterialColorController::ms_RTTI("NiMaterialColorController", &FnvControllerTypes::Point3);
const NiRTTI* NiMaterialColorController::GetRTTI() const
{
    return &ms_RTTI;
}

NiObject* __cdecl NiMaterialColorController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiMaterialColorController));
    return p ? ::new (p) NiMaterialColorController : nullptr;
}

NiObject* NiMaterialColorController::MakeClone(CloningProcess& kCloning)
{
    auto* pkObject = static_cast<NiMaterialColorController*>(NiMaterialColorController_CreateObject());
    NiSingleInterpController::CopyMemberData(pkObject, kCloning);
    pkObject->m_usMaterialFlags = m_usMaterialFlags;
    return pkObject;
}

void NiMaterialColorController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPoint3InterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

// 00A4B3C0, 00A4B470 and 00A4B540 use only the low three bits.
void NiMaterialColorController::GetPoint3Value(NiPoint3& value)
{
    auto* target = static_cast<NiMaterialProperty*>(m_pkTarget);
    const NiColor* color;
    switch (m_usMaterialFlags & 7)
    {
    case 0:
    case 1:
        color = &DAT_011f4998;
        break;
    case 2:
        color = &target->m_spec;
        break;
    case 3:
        color = target->m_external_emit ? target->m_external_emit : &target->m_emit;
        break;
    default:
        value.x = value.y = value.z = 0.0f;
        return;
    }
    value.x = color->r;
    value.y = color->g;
    value.z = color->b;
}

const char* NiMaterialColorController::GetControllerID() const
{
    switch (m_usMaterialFlags & 7)
    {
    case 0: return "AMB";
    case 1: return "DIFF";
    case 2: return "SPEC";
    case 3: return "SELF_ILLUM";
    default: return nullptr;
    }
}

bool NiMaterialColorController::IsEqual(NiObject* object) const
{
    if (!NiSingleInterpController::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiMaterialColorController*>(object);
    return ((other->m_usMaterialFlags ^ m_usMaterialFlags) & 7) == 0;
}

// 00BC3050 is also in the alpha controller table.
bool NiMaterialColorController::TargetIsRequired(NiObjectNET* candidate) const
{
    for (auto* type = candidate ? candidate->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &NiMaterialProperty::ms_RTTI)
            return true;
    return false;
}

// 00A461C0 -> 00A57780 -> 00A38FE0.
bool NiMaterialColorController::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

// 00A4B7C0 extracts eight legacy bits, not the light controller's six.
void NiMaterialColorController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_usMaterialFlags = (stream.m_usNiTimeControllerFlags >> 5) & 0xff;
    else
        FnvStartup::ReadStreamValue(stream, m_usMaterialFlags);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

void NiMaterialColorController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usMaterialFlags);
}

// 00A4B4B0 directly passes the borrowed data. There is no temporary retain.
void NiMaterialColorController::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
    {
        auto* data = static_cast<NiPosData*>(stream.GetLoadedObject());
        m_spInterpolator = new NiPoint3Interpolator(data);
        m_spInterpolator.m_pObject->Collapse();
    }
}

// 00A4B580. The update table at 00A4B6DC skips AMB and DIFF entirely.
// SELF_ILLUM always writes the local field even when reads use an external one.
void NiMaterialColorController::Update(NiUpdateData& update)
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
    auto* material = static_cast<NiMaterialProperty*>(m_pkTarget);
    for (float& channel : value.components)
    {
        if (channel < 0.0f)
            channel = 0.0f;
        else if (channel > 1.0f)
            channel = 1.0f;
    }
    switch (m_usMaterialFlags & 7)
    {
    case 2:
        ++material->m_uiRevID;
        material->m_spec = NiColor(value.x, value.y, value.z);
        break;
    case 3:
        ++material->m_uiRevID;
        material->m_emit = NiColor(value.x, value.y, value.z);
        break;
    }
}
'''


def material_color_loader(text, path):
    if path == 'include/NiMaterialColorController.h':
        text = edit(text, 'size 0x3c (here 0xb8)', 'size 0x3c')
        return block(text, 'public:\n', '};', '''public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    void Update(NiUpdateData&) override;
    const char* GetControllerID() const override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void GetPoint3Value(NiPoint3&) override;

    unsigned short m_usMaterialFlags = 0;
''')
    if path == SDM:
        text = edit(text, 'void NiMaterialColorController_CreateObject();',
                    'NiObject* __cdecl NiMaterialColorController_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz41, NiMaterialColorController_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz41, NiMaterialColorController_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz41);', 'NiStream::UnregisterObjectLoader(s_sz41);')
    if path == ANIM + 'nimaterialcolorcontroller.cpp':
        check_functions(text, 'a4b570 a4b790 a4b880 a4b3c0 a4b470 a4b4b0 a4b540 a4b580 a4b6f0 a4b740 a4b7c0')
        return MATERIAL
    return text
