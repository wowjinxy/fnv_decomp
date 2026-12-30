"""Separate component deltas and hierarchical transforms in the Win32 blend."""
from x86_blend_loaders import ANIM, check_functions
from x86_doors import block, edit

ACCUM = ANIM + 'niblendaccumtransforminterpolator'


def accum_math(text, path):
    if path == 'include/NiQuatTransform.h':
        return block(text, '    void Invert(NiQuatTransform*', '    void LoadBinary(', '''    void Invert(NiQuatTransform& dest) const;
    void HierInvert(NiQuatTransform& dest) const;
    NiQuatTransform HierApply(const NiQuatTransform& rhs) const;
    NiQuatTransform operator*(const NiQuatTransform& rhs) const;
    void ReferenceFrame(const NiQuatTransform& previous, NiMatrix3& frame) const;

''')
    if path == ANIM + 'niquattransform.cpp':
        check_functions(text, 'a38bb0 a2bdb0 a38a00 a38830 a38b60 a2bcf0 a386a0')
        text = block(text, '// NiQuaternion copied as plain data:', 'static constexpr float kInvalid', '')
        text = block(text, 'extern NiPoint3 DAT_011a8400;\nextern NiQuaternion DAT_011f3704;\nstruct QQuatOps',
                     '// PC 0x00a38b60 saves', '#include "fnv_win32_quat_transform_view.inl"\n\n')
        return text[:text.index('// local form of NiQuaternion: 0x00a2bcf0')] + '#include "fnv_win32_quat_math.inl"\n'
    if path == 'src/staging/blk_00a20000_o2.cpp':
        # A385D0 is now owned by NiQuatTransform, not an anonymous POD.
        return block(text, 'struct S_00a385d0_V3 {', '// FUN_00a3a730 :', '')
    if path == ACCUM + '_decl_variant.cpp':
        return edit(text, '.CombineTransforms(*value)', '.HierApply(*value)')
    if path != ACCUM + '.cpp':
        return text
    text = edit(text, '.TransformBy(inverse)', '.HierInvert(inverse)', 2)
    text = edit(text, '.Invert(&inverse)', '.Invert(inverse)', 3)
    for rhs, count in [('last', 1), ('current', 2), ('state->value', 1), ('kIter', 1)]:
        text = edit(text, f'.CombineTransforms(static_cast<void*>(&{rhs}))', ' * ' + rhs, count)
    text = edit(text, '.CombineTransforms(', '.HierApply(', 6)
    text = block(text, 'struct QQuatOps\n', 'static void RotateTranslation(', 'extern NiPoint3 DAT_011f426c;\n')
    text = edit(text, '    *reinterpret_cast<QQuatOps*>(&value.m_kRotate) = DAT_011a9ea4;',
                '    value.m_kRotate = 1.f;\n    value.qy = value.qz = value.qw = 0.f;')
    text = block(text, '        *reinterpret_cast<NiPoint3*>(&self->m_kAccumulatedTransformValue.m_kTranslate) =',
                 '        self->m_kAccumulatedTransformValue.m_fScale = 1.0f;',
                 '        SetTransformTranslationAndRotation(self->m_kAccumulatedTransformValue);\n')
    for indent, name, previous in [(8, 'firstRotation', 'state->value'), (12, 'secondRotation', 'first')]:
        begin = ' ' * indent + f'QQuatOps {name} = DAT_011a9ea4;'
        call = f'self->m_kAccumulatedTransformValue.ReferenceFrame({previous}, state->rotation);'
        end = 'productRotation.ToRotation(state->rotation);'
        i = text.index('\n' + begin) + 1
        text = text[:i] + ' ' * indent + call + text[text.index(end, i) + len(end):]
    return text
