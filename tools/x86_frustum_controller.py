"""Win32 camera FOV controller and its real float-controller base slots."""
from x86_doors import block, edit


FLOAT_METHODS = '''
// 00A2F8C0 clears the manager-controlled bit after the time constructor.
// 00A38E00 default constructs m_spInterpolator. 00A57640 adds no fields.
static_assert(sizeof(NiInterpController) == 0x34);
static_assert(offsetof(NiSingleInterpController, m_spInterpolator) == 0x34);
static_assert(sizeof(NiFloatInterpController) == 0x38);
NiInterpController::NiInterpController() throw()
{
    m_uiObjectFlags &= 0xffdf;
}
NiInterpController::~NiInterpController() throw() = default;
NiFloatInterpController::NiFloatInterpController() = default;
NiFloatInterpController::~NiFloatInterpController() = default;

// 00A57660, 00A57780, 00A57C00, 00A57C10 and 00A576C0 respectively.
const NiRTTI* NiFloatInterpController::GetRTTI() const
{
    return &FnvControllerTypes::Float;
}

bool NiFloatInterpController::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

void NiFloatInterpController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
}

bool NiFloatInterpController::IsEqual(NiObject* object) const
{
    return NiSingleInterpController::IsEqual(object);
}

void NiFloatInterpController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Float.m_pcName));
}
'''

FOV = '''#include "fnv_win32_light_controller_types.h"
#include "NiViewerStrings.h"
#include <cstddef>

static_assert(offsetof(NiCamera, m_kViewFrustum) + offsetof(NiFrustum, m_fRightBound) == 0xe0);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);

// 00FB4DA0: 011F3EC8 -> 011F4220.
extern const NiRTTI BSFrustumFOVController_ms_RTTI("BSFrustumFOVController", &FnvControllerTypes::Float);
const NiRTTI* BSFrustumFOVController::GetRTTI() const
{
    return &BSFrustumFOVController_ms_RTTI;
}

// 00A42EE0: same construction path as 00A42E90 (MakeClone).
BSFrustumFOVController::~BSFrustumFOVController() = default;
NiObject* __cdecl BSFrustumFOVController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(BSFrustumFOVController));
    return p ? new (p) BSFrustumFOVController : nullptr;
}

// 00A42D90, slot 58: check the supplied object, not the existing target.
bool BSFrustumFOVController::TargetIsRequired(NiObjectNET* object) const
{
    for (auto* type = object ? object->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &NiCamera::ms_kRTTI)
            return true;
    return false;
}

// 00A44D20 pairs with the existing old-version branch in 00A42D00.
void BSFrustumFOVController::LoadBinary(NiStream& stream)
{
    NiFloatInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

// 00A44CD0 / E0 / F0 forward with no extra controller state.
bool BSFrustumFOVController::RegisterStreamables(NiStream& stream)
{
    return NiFloatInterpController::RegisterStreamables(stream);
}

void BSFrustumFOVController::SaveBinary(NiStream& stream)
{
    NiFloatInterpController::SaveBinary(stream);
}

bool BSFrustumFOVController::IsEqual(NiObject* object) const
{
    return NiFloatInterpController::IsEqual(object);
}

// 00A42F10
void BSFrustumFOVController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiFloatInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(BSFrustumFOVController_ms_RTTI.m_pcName));
}

'''


def frustum(text):
    text = block(text, 'extern "C" void* BSFrustumFOVController_ms_RTTI;',
                 'extern const float NiInterpController_INVALID_TIME;', FOV)
    text = edit(text, 'pkCamera->FUN_00a6faf0(kFrustum);', 'pkCamera->UpdateViewFrustum(kFrustum);')
    # Slot 59 writes through its argument. Round the atan result to single
    # precision before doubling (00A42CD0 stores and reloads a dword).
    text = block(text, 'extern void FUN_00a57c10();',
                 '    NiCamera* pCamera = static_cast<NiCamera*>(m_pkTarget);',
                 '''void BSFrustumFOVController::UpdateFloatValue(float* value)
{
''')
    return edit(text, 'afOutValue = atan(v) * 2.0f;',
                '*value = static_cast<float>(atan(static_cast<double>(v))) * 2.0f;')
