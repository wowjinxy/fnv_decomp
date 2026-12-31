"""Win32 single/float controller slots, shared time sentinel and verified clone receivers."""
from x86_controller_targets import ANIM, PARTICLE
from x86_doors import block, edit

FLOAT = ANIM + 'nifloatinterpcontroller.cpp'
FLIP = ANIM + 'niflipcontroller.cpp'
SINGLE = ANIM + 'nisingleinterpcontroller.cpp'
ALPHA = ANIM + 'nialphacontroller.cpp'
TEXTURE = ANIM + 'nitexturetransformcontroller.cpp'
TIME_READERS = {ANIM + name + '.cpp' for name in (
    'niflipcontroller', 'nifloatsextradatacontroller', 'nigeommorphercontroller', 'nilightcolorcontroller')}

BLEND = '''
#include "NiBlendFloatInterpolator.h"
static_assert(sizeof(NiBlendFloatInterpolator) == 0x34);

// 00A411C0 ignores index and accumulateAnimations, passes the other three
// arguments to 00A40520. The flip override adds its own flag afterwards.
NiBlendInterpolator* NiFloatInterpController::GetBlendInterpolator(
    unsigned short, bool manager, bool, float threshold, unsigned char size)
{
    return new NiBlendFloatInterpolator(manager, threshold, size);
}

// 00A3A710 returns AL from the supplied interpolator's slot 42.
bool NiFloatInterpController::ControlsTransform(NiInterpolator* value, unsigned short) const
{
    return value->IsFloatValueSupported();
}
'''

FLIP_BLEND = '''// 00A4F2C0
static_assert(offsetof(NiBlendInterpolator, m_uFlags) == 0xc);
NiBlendInterpolator* NiFlipController::GetBlendInterpolator(
    unsigned short index, bool manager, bool accumulate, float threshold, unsigned char size)
{
    auto* blend = NiFloatInterpController::GetBlendInterpolator(index, manager, accumulate, threshold, size);
    blend->m_uFlags |= 2;
    return blend;
}

'''


def float_slots(text, path):
    # 01096324 is read-only FF7FFFFF. The other 13 imports are already const.
    if path in TIME_READERS:
        text = edit(text, 'extern float NiInterpController_INVALID_TIME;',
                    'extern const float NiInterpController_INVALID_TIME;')
    if path == ALPHA:
        return edit(text, 'static const float NiInterpController_INVALID_TIME =',
                    'extern const float NiInterpController_INVALID_TIME =')
    if path == SINGLE:
        # The explicit base call at 00C1BFF3 tests AL before looking up a modifier.
        text = edit(text, 'void __fastcall NiSingleInterpController_TargetIsRequiredType(',
                    'bool __fastcall CheckSingleInterpTarget(')
        return edit(text, '    controller->TargetIsRequired(controller->m_pkTarget);',
                    '    return controller->TargetIsRequired(controller->m_pkTarget);')
    if path == 'include/NiFloatInterpController.h':
        text = edit(text, '    void SetInterpolatorValue(NiInterpolator* interpolator, unsigned short index);\n', '')
        return edit(text, '    NiFloatInterpolator* CreateFadeNodeFromValue(unsigned short index);\n', '')
    if path == FLOAT:
        text = block(text, '// These entry points supply the float constructor', '// @fnv 0x00a576c0', '')
        text = edit(text, 'NiFloatInterpolator* NiFloatInterpController::CreateFadeNodeFromValue(',
                    'NiInterpolator* NiFloatInterpController::GetInterpolatorAtIndex(')
        text = edit(text, 'BSFadeNode::operator new(sizeof(NiFloatInterpolator))',
                    'NiMemObject::operator new(sizeof(NiFloatInterpolator))')
        return edit(text, 'void NiFloatInterpController::SetInterpolatorValue(',
                    'void NiFloatInterpController::SetInterpolatorForTarget(') + BLEND
    if path == 'src/staging/blk_00a40000_o2.cpp':
        return block(text, 'struct ControllerAllocation\n{', 'struct FUN_00a413d0_pair', '')
    if path == PARTICLE + 'nipsysmodifierfloatctlr.cpp':
        return block(text, 'struct FUN_00a3a710_shell', 'char* __cdecl _FUN_00a7d330(', '')
    if path == 'include/NiFlipController.h':
        text = edit(text, 'class NiAlphaController;\n', '')
        text = edit(text, 'NiAlphaController* clone', 'NiFlipController* clone')
        return edit(text, '    void __thiscall GetFloatValue(float* value);\n', '')
    if path == FLIP:
        text = edit(text, '#include "../../../../include/NiAlphaController.h"', '#include "NiBlendFloatInterpolator.h"')
        text = edit(text, 'NiAlphaController* dst', 'NiFlipController* dst')
        text = edit(text, '((NiFlipController*)dst)->', 'dst->', 2)
        text = edit(text, 'CopyMembers_00a4f920((NiAlphaController*)pkObject,', 'CopyMembers_00a4f920(pkObject,')
        text = edit(text, 'void NiFlipController::GetFloatValue(', 'void NiFlipController::UpdateFloatValue(')
        return block(text, 'struct FUN_00a40520\n', '// @fnv 0x00a4f350', FLIP_BLEND)
    # A4D4E3, A4B773 and A4691D call A57620 -> A38EF0. All have a
    # single interpolator, but the color controllers are not float controllers.
    if path in (ANIM + 'nilightcolorcontroller.cpp', ANIM + 'nimaterialcolorcontroller.cpp', TEXTURE):
        text = edit(text, '#include "../../../../include/NiAlphaController.h"\n', '')
        if path == ANIM + 'nilightcolorcontroller.cpp':
            text = block(text, 'struct CloningProcess\n', '// @fnv 0x00a4d4b0', '')
            return edit(text, '((NiAlphaController*)self)->CopyMemberData((NiAlphaController*)pkObject, kCloning);',
                        'self->NiSingleInterpController::CopyMemberData(pkObject, kCloning);')
        if path == TEXTURE:
            text = block(text, 'struct FUN_00a468f0_shell\n', '// @fnv 0x00a468f0', '')
            text = edit(text, 'NiTextureTransformController* __thiscall FUN_00a468f0_shell::Clone(',
                        'NiObject* NiTextureTransformController::MakeClone(')
        return edit(text, '((NiAlphaController*)this)->CopyMemberData((NiAlphaController*)pkObject, kCloning);',
                    'NiSingleInterpController::CopyMemberData(pkObject, kCloning);')
    if path == 'include/NiTextureTransformController.h':
        return edit(text, '    virtual const char* GetControllerID() const;',
                    '    NiObject* MakeClone(CloningProcess&) override;\n    virtual const char* GetControllerID() const;')
    return text
