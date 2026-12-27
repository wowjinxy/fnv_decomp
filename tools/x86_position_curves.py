"""Win32 position callbacks and the common animation key insertion search."""
from x86_doors import block, edit


def port_position_curves(text, path):
    if path == 'src/staging/blk_00a20000_o2_noehsc_variant.cpp':
        text = edit(text, 'bool FindKeyIndex(float t, TCBKeyS* keys, unsigned int count, '
                    'unsigned int* idx, unsigned int stride);\n', '', 4)
        text = edit(text, 'bool FindKeyIndex(float, ScalarKeyA2*, unsigned int, '
                    'unsigned int*, unsigned int);\n', '')
        for address, time, source, count, index, stride, size in (
            ('a2ccd0', 'fTime', 'pkOldKeys', 'uiNumKeys', 'uiIndex', 'sizeof(BoolKeyS)', 8),
            ('a28f50', 'fTime', 'pkOld', 'uiNumKeys', 'uiInsertAt', 'sizeof(TCBRotKeyS)', 36),
            ('a2a390', 'fTime', 'pkOld', 'uiNumKeys', 'uiIndex', 'sizeof(TimedRotationKey)', 20),
            ('a2ac30', 'fTime', 'pkKeys', '*puiNumKeys', 'uiIndex', 'sizeof(ColorKey)', 20),
            ('a2c1b0', 'fTime', 'oldKeys', '*uiNumKeys', 'index', '64', 64),
            ('a2c890', 'time', 'old', '*count', 'index', '28', 28),
            ('a2d000', 't', 'keys', '*pCount', 'idx', 'sizeof(QuatKey)', 20),
            ('a2d6c0', 'fTime', 'pkOld', 'uiNumKeys', 'uiInsert', 'sizeof(A2D6C0RotKey)', 20),
        ):
            original = source if address == 'a2c890' else '(TCBKeyS*)' + source
            text = edit(text, f'    if (FindKeyIndex({time}, {original}, {count}, &{index}, {stride}))',
                        f'    static_assert(sizeof(*{source}) == {size}, "PC 00{address} key stride");\n'
                        f'    if (NiAnimationKey::FindKeyIndex({time}, reinterpret_cast<NiAnimationKey*>({source}), '
                        f'{count}, {index}, {stride}))')
        return '#include "../../include/NiAnimationKey.h"\n' + text
    if path == 'src/staging/blk_00a20000_o2.cpp':
        text = block(text, 'void __cdecl NiTCBPosKey_Interpolate();',
                     'void __cdecl NiTCBPosKey_FillDerivedVals();', '')
        text = edit(text, 'void __cdecl NiTCBPosKey_ComputeMaxCurvature();\n', '')
        text = edit(text, 'void __cdecl NiTCBPosKey_FillDerivedVals();\n', '')
        text = block(text, 'struct A2B1D0Vec {', 'struct ElemA2 {', '')
        text = block(text, 'void EvaluateCubicKey();', 'void NiBezPosKey_ComputeMaxCurvature();\n', '')
        text = edit(text, 'void NiBezPosKey_ComputeMaxCurvature();\n', '')
        text = block(text, 'class A27C80Point3 {', 'class A281E0Heap {',
                     '#include "fnv_position_curve.inl"\n\n')
        text = block(text, 'struct S_00a2af70_V {', '    inline LocalVector3 LocalVector3::operator*(double', '')
        text = block(text, '// Scales amount by DAT_01034208,', 'struct NiStreamImpl {', '')
        # 00A27EE0 shares the same two read-only multipliers as the
        # derivative callbacks. Don't switch its constant to a C import
        # when removing the earlier C++ declarations.
        text = edit(text, 'double tcb = DAT_01011590;', 'double tcb = 2.0;')
        text = edit(text, 'double scale = DAT_01021928;', 'double scale = 3.0;')
        text = block(text, 'extern "C" int _NiPoint3_ZERO;',
                     'extern "C" void __cdecl NiEulerRotKey_LoadBinary', '#include "fnv_point_zero.h"\n')
        text = block(text, '    *(unsigned int*)&cur->in.x = (unsigned int)_NiPoint3_ZERO;',
                     '    if (idx != 0 && idx != *uiNumKeys)',
                     '    FnvPoint::CopyZero(&cur->in);\n    FnvPoint::CopyZero(&cur->out);\n')
        text = block(text, 'class A2A890Point3 {', 'struct VertexRecord {', '')
        text = block(text, 'struct KeyVec {', 'namespace fnv_00a2d690 {', '')
        text = block(text, 'struct Key415 {', 'struct FNVAnim;', '')
        text = block(text, 'struct S_00a2a7f0_V3 {', 'struct ElemA2 {', '')
        text = block(text, 'struct NiKeyA {', '// Stores six function pointers and a null', '')
        for name in ('NiKeyA::', 'NiKeyB::', 'NiKeyC::'):
            text = edit(text, '&' + name + 'Runtime_UpdateState_00a27470', '&ZeroPosition')
        text = edit(text, '&Runtime_UpdateState_00a27470', '&ZeroPosition', 2)
        # Use the existing global float-return and empty callbacks
        # (PC 00A291E0 and 00A29680) instead of namespace-local imports.
        text = block(text, 'namespace fnv_00a2d5b0 {', 'void __cdecl Object_CopyData_00a2d4a0();',
                     'float __cdecl Object_ComputeValue_00a291e0();\n'
                     'void __cdecl Object_DoNothing();\nnamespace fnv_00a2d5b0 {\n')
        text = edit(text, 'void __cdecl Object_CopyData_00a2d4a0();\nvoid __cdecl Object_DoNothing();',
                    'void __cdecl Object_CopyData_00a2d4a0();')
        text = edit(text, 'void __cdecl Object_ComputeValue_00a291e0();\n', '')
        # All seven callers start at a time float. Keep the PC stride
        # explicit: 00A2A620 names a different type for its 8-byte keys.
        text = edit(text, 'bool FindKeyIndex(float t, TCBKeyS* keys, unsigned int count, '
                    'unsigned int* idx, unsigned int stride);\n', '', 4)
        text = edit(text, 'bool FindKeyIndex(float, InsertPositionKey*, unsigned int, '
                    'unsigned int*, unsigned int);\n', '')
        for time, source, count, index, stride in (
            ('fTime', 'old', '*uiNumKeys', 'idx', 'sizeof(TCBKeyS)'),
            ('fTime', '(TCBKeyS*)pkOld', 'uiNumKeys', 'uiInsertIndex', '16'),
            ('t', '(TCBKeyS*)keys', '*pCount', 'idx', 'sizeof(LinPosKey)'),
            ('afTime', '(TCBKeyS*)data', '*pCount', 'idx', '8'),
            ('t', 'old', '*puiCount', 'idx', '8'),
            ('t', '(TCBKeyS*)oldKeys', '*puiCount', 'idx', 'sizeof(BezPosKey)'),
            ('time', 'old', 'count', 'index', '16'),
        ):
            keys = source.removeprefix('(TCBKeyS*)')
            text = edit(text, f'FindKeyIndex({time}, {source}, {count}, &{index}, {stride})',
                        f'NiAnimationKey::FindKeyIndex({time}, reinterpret_cast<NiAnimationKey*>({keys}), '
                        f'{count}, {index}, {stride})')
        text = block(text, '        NiAnimationKey* pkKey = pkKeys->GetKeyPointerByIndex(uiIndex, ucKeySize);',
                     '            bResult = false;',
                     '        float keyTime;\n'
                     '        memcpy(&keyTime, reinterpret_cast<const char*>(pkKeys) + uiIndex * ucKeySize, sizeof(keyTime));\n'
                     '        if (keyTime < fTime)\n            continue;\n        if (!(keyTime > fTime))\n')
        return '#include "fnv_position_curve.h"\n' + text
    if path == 'src/staging/blk_00a20000_od_o2_nood_variant.cpp':
        prefix, tail = text.split('struct Spl_a28060_Pt\n')
        if tail.count('// @fnv ') != 2 or not all(f'// @fnv 0x00{a}' in tail for a in ('a28060', 'a2b6d0')):
            raise ValueError('Review position curvature boundaries')
        return prefix + '#include "fnv_position_curvature.inl"\n'
    return text
