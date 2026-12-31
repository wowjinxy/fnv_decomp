"""Win32 0109687C: use one transform controller for both stream generations."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit

FACTORY = 'NiTransformController_CreateObject'
HEADER = '#include "NiTransformController.h"\n'
LOAD = '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiTransformController.h"
#include "NiTransformInterpolator.h"
#include "NiTransformData.h"
#include "NiStream.h"
#include <new>

NiObject* __cdecl NiTransformController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiTransformController));
    return p ? ::new (p) NiTransformController : nullptr;
}

NiObject* NiTransformController::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<NiTransformController*>(NiTransformController_CreateObject());
    NiSingleInterpController::CopyMemberData(copy, process);
    return copy;
}

bool NiTransformController::IsEqual(NiObject* other) const
{
    return NiSingleInterpController::IsEqual(other);
}

void NiTransformController::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0A010068)
    {
        auto* data = static_cast<NiTransformData*>(stream.GetLoadedObject());
        void* p = NiMemObject::operator new(sizeof(NiTransformInterpolator));
        m_spInterpolator = p ? ::new (p) NiTransformInterpolator(data) : nullptr;
        m_spInterpolator.m_pObject->Collapse();
    }
}
'''


def transform_controller(text, path):
    if path == SDM:
        text = edit(text, f'void {FACTORY}();', '', 2)
        for index in (34, 56):
            text = edit(text, f'FUN_00a64900(s_sz{index}, {FACTORY});',
                        f'NiStream::RegisterObjectLoader(s_sz{index}, {FACTORY});')
            text = edit(text, f'NiStream_UnregisterLoader(s_sz{index});',
                        f'NiStream::UnregisterObjectLoader(s_sz{index});')
        return HEADER + text
    if path == 'include/NiTransformController.h':
        # A57780 and A57C00 forward directly to the single-interpolator base.
        text = block(text, '    virtual bool RegisterStreamables(', '    virtual bool IsEqual(', '')
        text = block(text, '    void CopyMemberData(NiTransformController* clone, CloningProcess&',
                     '    bool IsTargetOfType(', '    static const NiRTTI ms_RTTI;\n')
        return text + '\nNiObject* __cdecl NiTransformController_CreateObject();\n'
    if path == 'include/NiTransformInterpolator.h':
        return edit(text, '    void SetTransformData(NiTransformData*);',
                    '    void SetTransformData(NiTransformData*);\n    void SetPoseValue(NiQuatTransform);')
    if path == ANIM + 'nitransformcontroller_o2_nood_variant.cpp':
        check_functions(text, 'a36810 a360b0 a361c0 a367c0')
        return LOAD
    if path == ANIM + 'nitransformcontroller_o2_variant.cpp':
        check_functions(text, 'a360d0 a36190 a36580 a36840 a36100 a38ef0 a36560 a36070 a364b0 a36590 a36620 a36680')
        # A38EF0 is already NiSingleInterpController::CopyMemberData.
        # Keep the BC3350 cleanup dependency and the independent 01096694 constructor.
        cleanup = text[text.index('struct RefObj\n'):text.index('struct FakeTransformController')]
        tread = text[text.index('extern int DAT_01096694;'):text.index('extern double DAT_010241b0;')]
        return '#include "fnv_win32_transform_controller.inl"\n' + cleanup + tread
    if path == 'src/fallout_shared/animation.cpp':
        # 4962D8 uses the PARENT, while 492E39 looks up the transform itself.
        text = edit(text, 'extern char const* const g_011f36ec_arg1;', '')
        text = edit(text, 'DynamicCastByRTTI(&g_011f36ec_arg1, pTimeController)',
                    'pTimeController->DynamicCast(&FnvControllerTypes::Single)')
        text = edit(text, 'extern "C" const NiRTTI g_011f36ec;', '')
        return HEADER + edit(text, '&g_011f36ec', '&NiTransformController::ms_RTTI')
    if path == ANIM + 'nicontrollersequence.cpp':  # A31D90
        text = edit(text, 'DAT_011f36bc, DAT_011f36e4, g_011f36ec;', 'DAT_011f36bc, DAT_011f36e4;')
        return HEADER + edit(text, '&g_011f36ec', '&NiTransformController::ms_RTTI')
    if path == ANIM + 'nioldanimationconverter.cpp':  # A4257E / A425C4
        text = edit(text, 'extern LcRTTI DAT_011f36ec;', '')
        text = edit(text, '&DAT_011f36ec', 'reinterpret_cast<const LcRTTI*>(&NiTransformController::ms_RTTI)')
        text = block(text, 'struct LcCtlrNew : LcCtlr', 'struct LcKeys\n', '')
        text = edit(text, '    void NiTransformController_NiTransformController();\n', '')
        return HEADER + edit(text, 'new (Object_DispatchCommandFour(0x38), 0) LcCtlrNew',
                             'reinterpret_cast<LcCtlr*>(NiTransformController_CreateObject())')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        # A42810, A4290B and A47E23 all compare against the same descriptor.
        text = edit(text, 'extern const NiRTTI DAT_011f36ec;', '')
        text = edit(text, '&DAT_011f36ec', '&NiTransformController::ms_RTTI', 2)
        text = edit(text, 'extern RTT g_011f4a38, g_011f36ec;', 'extern RTT g_011f4a38;')
        text = edit(text, '&g_011f36ec', 'reinterpret_cast<const RTT*>(&NiTransformController::ms_RTTI)')
        text = edit(text, '    ConvertedController* NiTransformController_NiTransformController();\n', '')
        return HEADER + block(text, '        ConvertedController* fresh = static_cast<ConvertedController*>(',
                              '        if (controller != fresh)', '''        auto* fresh = reinterpret_cast<ConvertedController*>(NiTransformController_CreateObject());
''')
    return text
