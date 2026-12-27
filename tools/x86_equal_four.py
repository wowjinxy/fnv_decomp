"""Win32 scene bounds and animation keys sharing the PC four-float test."""
from x86_doors import block, edit


FOUR = '#include "fnv_equal_four.h"\n'
ROTATION = '#include "fnv_invalid_rotation.h"\n'
WORDS = ('011f4208', '011f420c', '011f4210', '011f4214')


def invalid_rotation(text, blend):
    for address in WORDS:
        text = edit(text, f'extern int DAT_{address};\n', '', 2 if blend else 1)
    if blend:
        # Retain the caller's word-sized and volatile writes.
        for address, field in zip(WORDS, 'WXYZ'):
            text = edit(text, f'= DAT_{address};',
                        f'= FnvKeys::InvalidRotationWord(DAT_011f4208.m_f{field});', 3)
        text = edit(text, '*(NiQuaternion*)&DAT_011f4208', 'DAT_011f4208')
        text += '\nstatic_assert(offsetof(NiBlendQuaternionInterpolator, m_kQuaternionValue) == 0x30);\n'
        return ROTATION + edit(text,
            '*(NiQuadWords*)((char*)pkObject + 0x30) = *(NiQuadWords*)&DAT_011f4208;',
            'memcpy((char*)pkObject + 0x30, &DAT_011f4208, sizeof(DAT_011f4208));')
    text = block(text, '        *reinterpret_cast<int*>(&p->m_kQuaternionValue.m_fW)',
                 '        p->m_spQuaternionData.m_pObject = 0;',
                 '        memcpy(&p->m_kQuaternionValue, &DAT_011f4208, sizeof(DAT_011f4208));\n')
    text = edit(text, 'extern NiBound g_NiBoundDefault;',
                'NiQuaternion DAT_011f4208(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);')
    text = edit(text, '((NiBound*)&self->m_kQuaternionValue)->Object_HasEqualFloatComponents(g_NiBoundDefault)',
                'FnvScene::EqualFour(self->m_kQuaternionValue, DAT_011f4208)')
    text = block(text, '    // The original equality routine is declared by the shared NiBound header.',
                 '\n}', '    return FnvScene::EqualFour(a, b);')
    text = edit(text, 'extern NiQuaternion g_kInvalidQuat;\n', '')
    text = edit(text, 'g_kInvalidQuat', 'DAT_011f4208')
    text = edit(text, '(*(const NiQuaternion*)&DAT_011f4208)', 'DAT_011f4208', 2)
    text = edit(text, '*reinterpret_cast<const NiQuaternion*>(&DAT_011f4208)', 'DAT_011f4208')
    text += '\nstatic_assert(offsetof(NiQuaternionInterpolator, m_kQuaternionValue) == 0xc);\n'
    text += 'static_assert(offsetof(NiQuaternionInterpolator, m_spQuaternionData) == 0x1c);\n'
    return FOUR + ROTATION + text


def rotation_keys(text):
    text = block(text, 'struct Sub_a28 {', '// @fnv 0x00a28a80', '''struct Obj_a28 {
    float time;
    float quaternion[4];
};
static_assert(sizeof(Obj_a28) == 20 && offsetof(Obj_a28, quaternion) == 4);
// 00A3D520 checks just the key time.
static bool EqualRotationKey(const Obj_a28& a, const Obj_a28& b)
{
    return a.time == b.time && FnvScene::EqualFour(a.quaternion, b.quaternion);
}
''')
    text = block(text, '    if (!AreFloatsEqual(apObjA, apObjB))', '\n}', '''    return EqualRotationKey(*apObjA, *apObjB);''')
    text = block(text, '// UHelper layout as read off the image:', '// @fnv 0x00a28ea0', '''struct UHelper {
    Obj_a28 key;
    float intermediate[4];
};
static_assert(sizeof(UHelper) == 36 && offsetof(UHelper, intermediate) == 0x14);
''')
    text = edit(text, 'Object_ProcessAndReturnValue_00a28a80(key0, key1)',
                'Object_ProcessAndReturnValue_00a28a80(&key0->key, &key1->key)')
    text = edit(text, 'key0->unk14.Object_HasEqualFloatComponents(key1->unk14)',
                'FnvScene::EqualFour(key0->intermediate, key1->intermediate)')
    text = edit(text, 'bool Object_ProcessAndReturnValue_00a28a80(UHelper* a, UHelper* b);\n', '')
    # Slots 13 and 17 both have 20-byte records, not the 36-byte Bez key.
    text = edit(text, 'Object_ForwardCall_00a2d680(UHelper* a, UHelper* b)',
                'Object_ForwardCall_00a2d680(Obj_a28* a, Obj_a28* b)')
    text = block(text, 'struct A2BDE0Key {', '// Compares two rotation keys:', '''struct A2BDE0BezRotKey {
    Obj_a28 key;
    float m_fValueX, m_fValueY, m_fValueZ;
    float m_kInQuat[4], m_kOutQuat[4];
};
static_assert(sizeof(A2BDE0BezRotKey) == 64 && offsetof(A2BDE0BezRotKey, m_kInQuat) == 32 &&
              offsetof(A2BDE0BezRotKey, m_kOutQuat) == 48);
''')
    # Keep the existing external signature for the original non-const entry.
    text = edit(text, 'A2BDE0KeyEqual(kA, kB)', 'EqualRotationKey(kA.key, kB.key)')
    for q in ('m_kInQuat', 'm_kOutQuat'):
        text = edit(text, f'const_cast<NiBound&>(kA.{q}).Object_HasEqualFloatComponents(kB.{q})',
                    f'FnvScene::EqualFour(kA.{q}, kB.{q})')
    return FOUR + text


def port_four(text, path):
    if path == 'src/staging/blk_00a20000_o2.cpp':
        return rotation_keys(text)
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        text = block(text, 'struct FUN_00bc2d20_sub\n', 'struct FUN_00bc2d20_cls\n', '')
        text = edit(text, '    FUN_00bc2d20_sub m_ac;', '    float m_ac[4];')
        text = edit(text, '// Compares this object with another: checks FUN_00a5e600, m_bc equality, and if m_bc is nonzero delegates to m_ac.FUN_00a92660.',
                    'static_assert(offsetof(FUN_00bc2d20_cls, m_ac) == 0xac && offsetof(FUN_00bc2d20_cls, m_bc) == 0xbc);')
        return FOUR + edit(text, 'm_ac.Object_HasEqualFloatComponents(&pkObject->m_ac)',
                           'FnvScene::EqualFour(m_ac, pkObject->m_ac)')
    if not path.startswith('src/gamebryo2.2/corelibs/'):
        return text
    unit = path.rsplit('/', 1)[1]
    if unit in ('niquaternioninterpolator.cpp', 'niblendquaternioninterpolator.cpp'):
        return invalid_rotation(text, unit.startswith('niblend'))
    if unit == 'nipathinterpolator.cpp':
        return ROTATION + edit(text, 'extern NiQuaternion DAT_011f4208;\n',
                               'static_assert(offsetof(NiPathInterpolator, m_kRotation) == 0x3c);\n')
    if unit == 'niblendaccumtransforminterpolator.cpp':
        text = block(text, 'struct Q\n{', '// The shared transform has no equality declaration;',
                     'static_assert(offsetof(NiQuatTransform, m_kRotate) == 12 && offsetof(NiQuatTransform, m_fScale) == 28);\n')
        return edit(text, 'reinterpret_cast<const Q*>(&self->m_kRotate)->Object_HasEqualFloatComponents(*reinterpret_cast<const Q*>(&other.m_kRotate))',
                    'self->m_kRotate == other.m_kRotate && self->qy == other.qy && self->qz == other.qz && self->qw == other.qw')
    if unit == 'nigeometry.cpp':
        return FOUR + edit(text, '((NiBound*)m_kWorldBound)->Object_HasEqualFloatComponents(previous)',
                           'FnvScene::EqualFour(*reinterpret_cast<const NiBound*>(m_kWorldBound), previous)')
    if unit == 'nibspnode.cpp':
        text = edit(text, 'void __cdecl UnequalModelPlane();',
                    'static_assert(offsetof(NiBSPNode, m_pSphere) == 0xac);')
        return FOUR + block(text, '    if (((bool (__thiscall*)(const NiPlane*, const NiPlane&))UnequalModelPlane)',
                            '\n}', '    return FnvScene::EqualFour(apNode->m_pSphere, pkOther->m_pSphere);')
    return text
