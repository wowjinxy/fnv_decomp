"""Win32 rotation callbacks, shared sampler and four insertion paths."""
from x86_blend_loaders import ANIM, check_functions
from x86_doors import block, edit
from x86_rotation_fill import CRT, KEY, OWNER, QUAT, VARIANT
from x86_rotation_data import INTERP

HEADER = '#include "fnv_win32_rotation_sample.h"\n'
KEYS = '#include "nirotkey_decls.h"\n'
BODIES = {
    OWNER: (
        ('a286e0 a289b0', 'typedef NiQuaternion* (NiQuaternion::*ReturningQuaternionSetter)',
         '// 00A3D520 checks just the key time.'),
        ('a28d90', 'struct SpawnTarget\n', '// @fnv 0x00a28ea0'),
        ('a2ab90', 'struct FUN_00a6e330_StandIn {', '// @fnv 0x00a2ae90'),
        ('a2bc60', 'namespace fnv_00a2bc60 {', '// Compares two rotation keys:'),
    ),
    VARIANT: (
        ('a28f50 a2ac30 a2c1b0', 'struct QuatS\n', '#include "fnv_win32_tcb_float.h"'),
        ('a2d6c0', '// local form of NiQuaternion: 0x00a2d6c0', '// Preserve the inline sequence-pointer'),
    ),
}
BINDINGS = (
    ('Interpolate', 12, 'FUN_00a28cb0_Fn6', 'Identity'),
    ('Interpolate', 13, 'Runtime_ForwardCall_00a2ab90', 'SampleLinear'),
    ('Interpolate', 14, 'CallSpawnTarget', 'SampleBezier'),
    ('Interpolate', 15, 'InvokeSpawnTarget', 'SampleTCB'),
    ('Insert', 13, 'NiRotKey_FillDerivedVals_AllocateStorage_00a2ac30', 'InsertLinear'),
    ('Insert', 14, 'NiBezRotKey_Insert', 'InsertBezier'),
    ('Insert', 15, 'NiTCBRotKey_Insert', 'InsertTCB'),
    ('Insert', 17, 'Object_ProcessAndReturnValue_00a2d6c0', 'InsertStep'),
)


def rotation_sample(text, path):
    for addresses, start, end in BODIES.get(path, ()):
        a = text.index(start)
        b = text.index(end, a)
        check_functions(text[a:b], addresses)
        text = edit(text, text[a:b], '')
    if path == CRT:
        for op, slot, old, new in BINDINGS:
            text = edit(text, f'void __cdecl {old}();\n', '')
            lhs = f'FnvKeys::registry.functions[FnvKeys::{op}][{slot}] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, lhs + f'(&{old});', lhs + f'(&FnvRotation::{new});')
        return HEADER + text
    if path == QUAT:
        text = edit(text, 'extern const unsigned int DAT_011a9e98[3];',
                    'static constexpr unsigned int DAT_011a9e98[3] = {1, 2, 0};')
        text = edit(text, 'extern double DAT_0109c9d0;\nextern double DAT_0109c9d8;',
                    'static constexpr double DAT_0109c9d0 = 0.5854921936988831;\n'
                    'static constexpr double DAT_0109c9d8 = 0.8227968811988831;')
        return HEADER + edit(text, 'float NiQuaternion_CounterWarp(', 'float NiQuaternion::CalculateSlerpWeight(')
    if path == ANIM + 'nirotkey_decls.h':
        text = edit(text, 'struct TimedRotationKey\n{', 'class TimedRotationKey\n{\npublic:')
        text = edit(text, 'extern "C" double DAT_010241b0;', '')
        return edit(text, 'typedef void(__cdecl* NiRotKeyInterpFn)(float, const TimedRotationKey*, const TimedRotationKey*, NiQuaternion*);',
                    'typedef void(__cdecl* NiRotKeyInterpFn)(float, const char*, const char*, void*);')
    if path == KEY:
        text = edit(text, 'fTime == DAT_010241b0', 'fTime == -FLT_MAX')
        text = edit(text, 'return pkKeys[0].m_kRotationValue;', '''{
                float value[4];
                std::memcpy(value, reinterpret_cast<const char*>(pkKeys) + 4, sizeof(value));
                return NiQuaternion(value[0], value[1], value[2], value[3]);
            }''')
        # The Euler routine takes erased pointers and absolute time.
        text = edit(text, 'DAT_011f3cc0[eType](fTime, pkKeys, 0, &kEulerResult);',
                    '''using Euler = void (__cdecl*)(float, const void*, const void*, void*);
        FnvKeys::View<Euler>{FnvKeys::Interpolate, 12}[eType](fTime, pkKeys, nullptr, &kEulerResult);''')
        text = edit(text, 'DAT_011f3cc0[eType](fInterpFactor, pkLower, pkUpper, &kResult);',
                    '''DAT_011f3cc0[eType](fInterpFactor, reinterpret_cast<const char*>(pkLower),
                               reinterpret_cast<const char*>(pkUpper), &kResult);''')
        return '#include <cfloat>\n#include <cstring>\n' + text + '\n#include "fnv_win32_rotation_sample.inl"\n'
    if path == INTERP:
        text = block(text, 'struct TimedRotationKey\n', 'inline void ClearQuaternionData(', KEYS)
        text = block(text, 'NiQuaternion __cdecl FUN_00a28740(', 'inline bool NiQuaternionInterpolator::TimeHasChanged', '')
        return edit(text, 'FUN_00a28740(fTime, pkKeys, eType, uiNumKeys, &m_uiLastIdx, ucSize)',
                    'TimedRotationKey::InterpolatePosition(fTime, pkKeys, static_cast<NiAnimationKey::KeyType>(eType), uiNumKeys, m_uiLastIdx, ucSize)')
    if path == ANIM + 'nitransforminterpolator.cpp':
        return block(text, 'class TimedRotationKey : public NiAnimationKey', 'class TimedAnimationKey :', KEYS)
    if path == ANIM + 'bsrotaccumtransfinterpolator.cpp':
        text = block(text, 'struct TimedRotationKey\n', 'inline TimedRotationKey* BSRotAccumTransfInterpolator::GetRotData', KEYS)
        text = block(text, 'struct QuaternionValue\n', 'inline NiQuatTransform& NiQuatTransform::operator=', '')
        text = edit(text, 'ConjugateValue __cdecl FUN_00a6dc00(const QuaternionValue&);', '')
        text = edit(text, 'QuaternionValue __cdecl FUN_00a28740(float, void*, int, unsigned int, unsigned int&, unsigned char);', '')
        return '#include "fnv_win32_rotation_math.h"\n' + block(
            text, '        QuaternionValue rotation = FUN_00a28740(', '        m_usLastRotIdx = (unsigned short)index;', ACCUM)
    return text


ACCUM = '''        const auto rotation = TimedRotationKey::InterpolatePosition(time, static_cast<TimedRotationKey*>(keys),
            static_cast<NiAnimationKey::KeyType>(type), count, index, stride);
        if (object)
        {
            const auto composed = FnvRotation::Accumulate(object->m_kLocal.m_Rotate, rotation, PrevKeyRot);
            memcpy(&m_kTransformValue.m_kRotate, &composed, sizeof(composed));
        }
        else
            memcpy(&m_kTransformValue.m_kRotate, &rotation, sizeof(rotation));
        memcpy(&PrevKeyRot, &rotation, sizeof(rotation));
'''
