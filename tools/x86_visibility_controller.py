"""Win32 visibility controller and Boolean interpolator virtual dispatch."""
from x86_controller_targets import ANIM
from x86_doors import block, edit

BOOL = ANIM + 'niboolinterpcontroller.cpp'
VIS = ANIM + 'niviscontroller.cpp'

BOOL_SLOTS = '''#include "NiBlendBoolInterpolator.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_controller_types.h"

// 00FB55A0: 011F4228 derives from the single-interpolator descriptor.
extern const NiRTTI FnvBoolControllerType("NiBoolInterpController", &FnvControllerTypes::Single);

const NiRTTI* NiBoolInterpController::GetRTTI() const { return &FnvBoolControllerType; }

// 0109AC54: these four slots are the same parent forwarders as 0109AB44.
void NiBoolInterpController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
}

void NiBoolInterpController::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
}

bool NiBoolInterpController::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

void NiBoolInterpController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
}

void NiBoolInterpController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvBoolControllerType.m_pcName));
}

// 00A57750: first and third arguments are unused. 00A56560 takes only
// manager control, threshold and size.
NiBlendInterpolator* NiBoolInterpController::GetBlendInterpolator(
    unsigned short, bool managed, bool, float threshold, unsigned char size)
{
    return new NiBlendBoolInterpolator(managed, threshold, size);
}

// 00C32BC0 uses NiInterpolator slot 41 (Boolean support).
bool NiBoolInterpController::ControlsTransform(NiInterpolator* interpolator, unsigned short) const
{
    return interpolator->IsBoolValueSupported();
}

'''

HEADER = '''    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Update(NiUpdateData&) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void GetPoseValue(bool&) override;'''

VIS_SLOTS = '''#include "NiViewerStrings.h"
#include <cstddef>
extern const NiRTTI FnvBoolControllerType;
namespace FnvStartup { extern const NiRTTI NiAVObjectRTTI; }
static_assert(offsetof(NiUpdateData, pad5) == 8);
static_assert(offsetof(NiAVObject, m_uFlags) == 0x30);

// 00FB4EA0: 011F3F08 -> 011F4228.
extern const NiRTTI FnvVisibilityType("NiVisController", &FnvBoolControllerType);
const NiRTTI* NiVisController::GetRTTI() const { return &FnvVisibilityType; }

NiObject* __cdecl NiVisController_CreateObject()
{
    void* memory = NiMemObject::operator new(sizeof(NiVisController));
    return memory ? new (memory) NiVisController : nullptr;
}

// 00A44DE0 is shared with the transform controller.
static bool IsSceneTarget(NiObjectNET* target)
{
    for (auto* type = target ? target->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &FnvStartup::NiAVObjectRTTI)
            return true;
    return false;
}

bool NiTransformController::IsTargetOfType(NiObjectNET* target) const
{
    return IsSceneTarget(target);
}

bool NiVisController::TargetIsRequired(NiObjectNET* target) const
{
    return IsSceneTarget(target);
}

void NiVisController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBoolInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvVisibilityType.m_pcName));
}

void NiVisController::LoadBinary(NiStream& stream)
{
    NiBoolInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

'''

CLONE = '''// 00A57620 -> 00A38EF0 -> 00A2F8A0 -> 00A6CFE0.
void __fastcall CopyTimeControllerMembers(NiTimeController*, int, NiTimeController*, CloningProcess&);
void NiInterpController::CopyMemberData(NiInterpController* dest, CloningProcess& process)
{
    CopyTimeControllerMembers(this, 0, dest, process);
}

void NiSingleInterpController::CopyMemberData(NiSingleInterpController* dest, CloningProcess& process)
{
    NiInterpController::CopyMemberData(dest, process);
    if (auto* interp = m_spInterpolator.m_pObject)
        dest->m_spInterpolator = static_cast<NiInterpolator*>(interp->CloneObject(process));
}

void NiFloatInterpController::CopyMemberData(NiFloatInterpController* dest, CloningProcess* process)
{
    NiSingleInterpController::CopyMemberData(dest, *process);
}

NiObject* NiVisController::MakeClone(CloningProcess& process)
{
    auto* dest = static_cast<NiVisController*>(NiVisController_CreateObject());
    NiSingleInterpController::CopyMemberData(dest, process);
    return dest;
}

'''


def visibility_controller(text, path):
    if path == 'include/NiBoolInterpController.h':
        # 0109AC54 slot 59, overridden by 01097E8C.
        return edit(text, 'virtual void GetPoseValue(bool& value);',
                    'virtual void GetPoseValue(bool& value) = 0;')
    if path == 'include/NiVisController.h':
        return edit(text, '    void GetVisibility(bool& bValue);', HEADER)
    if path == BOOL:
        text = block(text, 'NiBlendInterpolator* __fastcall ConstructBlendInterpolator(',
                     'void NiBoolInterpController::SetBoolInterpolatorValue(', BOOL_SLOTS)
        return edit(text, 'void NiBoolInterpController::SetBoolInterpolatorValue(',
                    'void NiBoolInterpController::SetInterpolatorForTarget(')
    if path != VIS:
        return text
    text = edit(text, 'void NiVisController::GetVisibility(', 'void NiVisController::GetPoseValue(')
    text = block(text, 'extern void* g_011f3f08;', 'inline void NiInterpolator::IncRefCount()', VIS_SLOTS)
    text = block(text, 'void __cdecl LinkBoolControllerBase();',
                 '    if (kStream.m_uiNifFileVersion < 0x0A010068)', '''void NiVisController::LinkObject(NiStream& kStream)
{
    NiBoolInterpController::LinkObject(kStream);
''')
    text = block(text, 'void __cdecl CopyVisControllerMembers();',
                 'extern const float NiInterpController_INVALID_TIME;', CLONE)
    text = edit(text, 'void __fastcall UpdateVisController(NiVisController* controller, void*, NiUpdateData& kUpdateData)',
                'void NiVisController::Update(NiUpdateData& kUpdateData)')
    text = edit(text, 'GetVisManagerControlled(controller)', 'GetVisManagerControlled(this)')
    text = edit(text, 'GetVisManagerControlled(const NiVisController* controller)',
                'GetVisManagerControlled(const NiVisController* self)')
    text = edit(text, 'controller->m_uiObjectFlags', 'self->m_uiObjectFlags')
    # The two receiver reads in LinkObject and nine in Update now use this.
    text = edit(text, 'controller->', 'this->', 11)
    return ('#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_DTOR\n'
            '#include "NiFloatInterpController.h"\n' + text)
