"""Typed Win32 rotation callbacks and the quaternion math they share."""
from x86_blend_loaders import check_functions
from x86_doors import block, edit
from x86_rotation_io import CRT, KEY, OWNER, VARIANT

QUAT = 'src/gamebryo2.2/corelibs/nimain/niquaternion.cpp'
EXP = 'src/staging/blk_00a80000_o2.cpp'
HEADER = '#include "fnv_win32_rotation_fill.h"\n'
MATH = '#include "fnv_win32_rotation_math.h"\n'

INTERMEDIATE = '''// @fnv 0x00a6dd50
NiQuaternion __cdecl NiQuaternion_Intermediate(const NiQuaternion& previous, const NiQuaternion& current,
                                             const NiQuaternion& next)
{
    using namespace FnvRotation;
    const auto inverse = Conjugate(current);
    const auto right = NiQuaternion_Log(HamiltonProduct(inverse, next));
    const auto left = NiQuaternion_Log(HamiltonProduct(inverse, previous));
    return HamiltonProduct(current, NiQuaternion_Exp((right + left) * -.25f)); // 0109C9E0
}

'''


def rotation_fill(text, path):
    if path == QUAT:
        text = block(text, 'struct Quaternion\n', '#include <math.h>\nextern const float g_fQuatPi;', INTERMEDIATE)
        return MATH + edit(text, 'extern const float g_fQuatPi;  // 0x0109c9c4',
                           'static constexpr float g_fQuatPi = 3.14159274f; // 0109C9C4')
    if path == EXP:
        text = block(text, 'extern "C" float epsilon;', '// @fnv 0x00a88970', '')
        text = edit(text, 'FUN_00a88970_q NiQuaternion_Exp(const FUN_00a88970_v& v)',
                    'NiQuaternion __cdecl NiQuaternion_Exp(const NiQuaternion& v)')
        text = block(text, '    float fScaleMultiplier = v.x * v.x', '\n}', EXP_BODY)
        return MATH + text
    if path == KEY:
        return text + '\n#include "fnv_win32_rotation_fill.inl"\n'
    if path == CRT:
        for name, fn, count in (('FUN_00a28cb0_Fn9', 'Fill', 1),
                                ('NiRotKey_FillDerivedVals_Thunk', 'FillLinear', 2),
                                ('NiBezRotKey_FillDerivedVals', 'FillBezier', 1),
                                ('NiTCBRotKey_FillDerivedVals', 'FillTCB', 1)):
            text = edit(text, f'void __cdecl {name}();\n', '', count)
            text = edit(text, f'(&{name});', f'(&FnvRotation::{fn});', count)
        return HEADER + text
    if path == OWNER:
        for addresses, begin, end in (
            ('a28dc0', '// Reconstruction of FUN_00a28dc0.', '// @fnv 0x00a28ea0'),
            ('a2beb0 a2c130', 'struct TQuat {', 'struct ShapeValues {'),
            ('a2d670', 'struct FNVAnim;', '// @fnv 0x00a2d680'),
            ('a28ab0', 'class TimedRotationKey {', 'extern "C" unsigned char DAT_011f367d;'),
        ):
            start = text.index(begin)
            check_functions(text[start:text.index(end, start)], addresses)
            text = block(text, begin, end, '')
    if path == VARIANT:
        for old, new in (('NiRotKey_FillDerivedVals(pkNew, *puiNumKeys,', 'FnvRotation::Fill(pkNew, *puiNumKeys,'),
                         ('NiRotKey_FillDerivedVals(pkNew, uiNumKeys,', 'FnvRotation::Fill(pkNew, uiNumKeys,'),
                         ('NiTCBRotKey_FillDerivedVals(newKeys,', 'FnvRotation::FillTCB(newKeys,'),
                         ('NiBezRotKey_FillDerivedVals((FNVAnim*)pkNewKeys,', 'FnvRotation::FillBezier(pkNewKeys,')):
            text = edit(text, old, new)
        return HEADER + text
    return text


EXP_BODY = '''    const float length = sqrtf(v.m_fX * v.m_fX + v.m_fY * v.m_fY + v.m_fZ * v.m_fZ);
    float sine, cosine;
    fnv_SinCos(length, sine, cosine);
    const float scale = fabsf(sine) < 1e-3f ? 1.f : sine / length; // 0109C9C0
    return NiQuaternion(cosine, v.m_fX * scale, v.m_fY * scale, v.m_fZ * scale);'''
