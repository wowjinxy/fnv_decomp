"""Wire the pre-10.1.0.104 converter to the native post-process registry."""
from x86_bool_data import ANIM, SDM, SHELL
from x86_doors import block, edit

HEADER = '#include "fnv_win32_legacy_animation.h"\n'


def legacy_animation(text, path):
    if path == SDM:
        for declaration in ('void __cdecl RemovePostProcess(void(__cdecl* pfnCallback)());',
                            'void __cdecl NiOldAnimationConverter_Convert();',
                            'void FUN_00a64920(void (*)());', 'void NiOldAnimationConverter_Convert();'):
            text = edit(text, declaration + '\n', '')
        text = edit(text, 'RemovePostProcess(NiOldAnimationConverter_Convert);',
                    'NiStream::RemovePostProcess(NiOldAnimationConverter_Convert);')
        return HEADER + edit(text, 'FUN_00a64920(NiOldAnimationConverter_Convert);',
                             'NiStream::RegisterPostProcess(NiOldAnimationConverter_Convert);')
    if path == SHELL:
        text = block(text, 'extern const NiRTTI NiNodeRTTI_a42b70;', 'struct StubController : NiObject',
                     '#include "fnv_win32_legacy_animation.inl"\n\n')
        text = edit(text, 'void __cdecl CreateInterpolator(StubController* p);',
                    'struct LcOld;\nextern "C" void __cdecl CreateInterpolator(LcOld*);')
        text = edit(text, 'CreateInterpolator(pkCtrl);', 'CreateInterpolator(reinterpret_cast<LcOld*>(pkCtrl));')
        text = edit(text, '&NiNodeRTTI_a42b70, pkObject', '&FnvStartup::NiAVObjectRTTI, pkObject')
        for old, kind in [('CtrlRTTI_A_a42b70', 'Roll'), ('NiLookAtController_ms_RTTI', 'LookAt'),
                          ('CtrlRTTI_C_a42b70', 'Path')]:
            text = edit(text, f'&{old}, pkCtrl', f'&FnvLegacyAnimation::{kind}RTTI, pkCtrl')
        return HEADER + block(text, 'extern int DAT_011f4304;', 'struct FUN_00a42f80_base', CONVERT)
    if path in (ANIM + 'nifloatcontroller.cpp', ANIM + 'nirollcontroller.cpp',
                ANIM + 'nipathcontroller.cpp', ANIM + 'nilookatcontroller.cpp'):
        return HEADER + viewer(text, path)
    return text


CONVERT = '''static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);
static_assert(offsetof(StubController, m_pkNext) == 0x30);
static_assert(offsetof(StubAVObject, m_pControllers) == 0x0c);
static_assert(offsetof(StubAVObject, m_kChildList) + offsetof(StubChildArray, m_pBase) == 0xa0);
static_assert(offsetof(StubAVObject, m_kChildList) + offsetof(StubChildArray, m_usSize) == 0xa6);

// @fnv 0x00a42c80
void __cdecl NiOldAnimationConverter_Convert(NiStream& stream, NiObject* root)
{
    if (stream.m_uiNifFileVersion >= 0x0a010068 || !root)
        return;
    if (IsKindOfRTTI(&FnvStartup::NiObjectNETRTTI, root))
        NiOldAnimationConverter_RecurseScene(&stream, reinterpret_cast<StubAVObject*>(root));
}

'''


def viewer(text, path):
    if path == ANIM + 'nifloatcontroller.cpp':
        text = edit(text, 'extern char const* const g_011f3f58_arg1;', '')
        return edit(text, '_FUN_00a7d330(g_011f3f58_arg1)',
                    'NiViewerStrings_NiGetViewerString_Title(FnvLegacyAnimation::FloatRTTI.m_pcName)')
    if path == ANIM + 'nirollcontroller.cpp':
        text = edit(text, 'extern const char* const g_011f3f58_arg1;', '')
        text = edit(text, 'const char* const* __cdecl NiFloatController_GetRTTI()',
                    'const NiRTTI* __cdecl NiFloatController_GetRTTI()')
        text = edit(text, 'return &g_011f3f58_arg1;', 'return &FnvLegacyAnimation::FloatRTTI;')
        text = edit(text, 'extern void* g_011f3f58;', '')
        kind, old = 'Roll', 'g_011f3f58'
    elif path == ANIM + 'nipathcontroller.cpp':
        text = edit(text, 'extern NiRTTI* g_011f3f80;', '')
        text = edit(text, 'return reinterpret_cast<NiRTTI*>(&g_011f3f80);', 'return &g_011f3f80;')
        kind, old = 'Path', 'g_011f3f80'
    else:
        text = edit(text, 'extern "C" void* NiLookAtController_ms_RTTI;', '')
        kind, old = 'LookAt', 'NiLookAtController_ms_RTTI'
    fn = f'__cdecl Ni{kind}Controller_GetRTTI()'
    text = edit(text, ('NiRTTI* ' if kind == 'Path' else 'void* ') + fn, 'const NiRTTI* ' + fn)
    text = edit(text, f'return &{old};', f'return &FnvLegacyAnimation::{kind}RTTI;')
    return edit(text, f'_FUN_00a7d330((const char*){old})',
                f'NiViewerStrings_NiGetViewerString_Title(FnvLegacyAnimation::{kind}RTTI.m_pcName)')
