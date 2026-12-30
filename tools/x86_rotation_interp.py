"""Win32 NiQuaternionInterpolator: data, cache and distinct Euler channel range."""
from x86_blend_loaders import SDM, check_functions
from x86_doors import block, edit
from x86_rotation_data import INTERP, POINTERS

HEADER = '#include "NiQuaternionInterpolator.h"\n'


def rotation_interp(text, path):
    if path == SDM:
        text = edit(text, 'void CreateNiQuaternionInterpolator();', '')
        return HEADER + edit(text, 'FUN_00a64900(s_sz48, CreateNiQuaternionInterpolator);',
                             'NiStream::RegisterObjectLoader(s_sz48, CreateNiQuaternionInterpolator);')
    if path == 'include/NiQuaternionInterpolator.h':
        text = edit(text, '    virtual void LinkObject(NiStream& arStream);\n', '')
        text = block(text, '    NiAnimationKey::KeyContent __stdcall GetKeyContent();',
                     '    NiQuaternion m_kQuaternionValue;', '    static const NiRTTI ms_RTTI;\n\n')
        return '#include "NiPointer.h"\n' + text + '\nNiObject* __cdecl CreateNiQuaternionInterpolator();\n'
    if path == INTERP:
        check_functions(text, 'a487e0 a48960 a48ab0 a48d70 a48a20 a48dd0 a48800 '
                              'a48820 a48a50 a48bc0 a48ea0 a48c80 a48ac0 a48e20')
        # Keep FB5530's single invalid value and A48800's pose check.
        begin = text.index('NiQuaternion DAT_011f4208(')
        end = text.index('\n}', text.index('bool __fastcall IsQuaternionPose(')) + 2
        return (POINTERS + HEADER + '#include "fnv_invalid_rotation.h"\n#include "fnv_equal_four.h"\n' +
                text[begin:end] + '\n#include "fnv_win32_rotation_interp.inl"\n')
    return text
