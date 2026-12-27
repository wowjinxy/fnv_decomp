"""Use the two verified Win32 position layouts for sampling and curvature."""
from x86_doors import block, edit


def port_position_curves(text, path):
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
        return '#include "fnv_position_curve.h"\n' + text
    if path == 'src/staging/blk_00a20000_od_o2_nood_variant.cpp':
        prefix, tail = text.split('struct Spl_a28060_Pt\n')
        if tail.count('// @fnv ') != 2 or not all(f'// @fnv 0x00{a}' in tail for a in ('a28060', 'a2b6d0')):
            raise ValueError('Review position curvature boundaries')
        return prefix + '#include "fnv_position_curvature.inl"\n'
    return text
