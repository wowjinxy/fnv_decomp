"""Win32 DA4920 flips the agent pair and calls CB21E0 on its embedded pose."""
from x64_hk_transformed import PROCESS
from x64_hk_relative import TRANSFORM

FLIP = PROCESS.replace('_rtm_variant.cpp', '.cpp')
MATRIX = TRANSFORM.replace('hktransform.cpp', 'hkmatrix3.cpp')
CHAIN = 'src/havok/physics/constraintsolver/constraint/chain/hkpchainbuildjacobian.cpp'


def port_flip_input(s, path):
    if path == CHAIN:
        start = s.index('#define HKM3_FROM_TRANSPOSED')
        end = s.index('#undef HKM3_FROM_TRANSPOSED', start) + len('#undef HKM3_FROM_TRANSPOSED')
        if 'hkMatrix3::_setTranspose' not in s[start:end]:
            raise ValueError(path)
        return s[:start] + s[end:]
    if path == TRANSFORM:
        if s.count('g_vectorSignMask') != 2:
            raise ValueError(path)
        s = s.replace('extern const __m128 g_vectorSignMask;',
                      'alignas(16) static const unsigned inverseSigns[4] = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u};')
        s = s.replace('g_vectorSignMask);', '*reinterpret_cast<const __m128*>(inverseSigns));')
        start = s.index('void FUN_00cb21e0_shell::hkTransform_setInverse(')
        end = s.index('\n}', start) + 2
        return s[:start] + '''void hkTransform::SetConjugate(const hkTransform& t)
{
    static_assert(sizeof(hkTransform) == sizeof(S_00cb21e0_Transform));
    static_assert(offsetof(S_00cb21e0_Transform, m_vTranslation) == 0x30);
    reinterpret_cast<S_00cb21e0_Transform*>(this)->Body(reinterpret_cast<const S_00cb21e0_Transform&>(t));
}

void FUN_00cb21e0_shell::hkTransform_setInverse(const Matrix44* t)
{
    reinterpret_cast<hkTransform*>(this)->SetConjugate(*reinterpret_cast<const hkTransform*>(t));
}''' + s[end:]
    if path not in (FLIP, PROCESS):
        return s
    start = s.index('struct S00da4920_Sub')
    header = '#include "fnv_win32_hk_flip_input.h"\n'
    if path == FLIP:
        end = s.index('\n}', s.index('static __declspec(noinline) void hkAgent1nMachine_flipInput(', start)) + 2
        return s[:start] + header + '''
// @fnv 0x00da4920
static __declspec(noinline) void hkAgent1nMachine_flipInput(S00da4920_Blob* src, S00da4920_Blob* dst)
{
    dst->bodyA = src->bodyB;
    dst->bodyB = src->bodyA;
    dst->context = src->context;
    dst->manager = src->manager;
    alignas(16) static const unsigned signs[] = {0x80000000u, 0x80000000u, 0x80000000u, 0};
    dst->velocity = _mm_xor_ps(src->velocity, *reinterpret_cast<const __m128*>(signs));
    dst->transform.SetConjugate(src->transform);
}''' + s[end:]
    end = s.index('\n', s.index('void S00da4920_entry(', start))
    s = s[:start] + header + s[end:]
    for name, record, fields in [
        ('InvertAgentSubtypeMarker', 'AgentSubtypeMarker',
         ('m_pBodyA', 'm_pBodyB', 'm_pRayCastInput', 'm_pContactManager', 'm_kTransform', 'm_vSubtypePosition')),
        ('Q50', 'Q14', ('q72', 'q65', 'q34', 'q59', 'm_kTransform', 'q76'))
    ]:
        start = s.index('\n{', s.index(f'void {name}({record}& in, {record}& out)'))
        end = s.index('\n}', start)
        if 'out.m_kTransform.SetConjugate(in.m_kTransform);' not in s[start:end]:
            raise ValueError(path)
        checks = ''.join(f'    static_assert(offsetof({record}, {field}) == {offset:#x});\n'
                         for field, offset in zip(fields, (0, 4, 12, 16, 32, 112)))
        s = s[:start] + f'\n{{\n    static_assert(sizeof({record}) == 0x80);\n' + checks + '''    ::S00da4920_entry(reinterpret_cast<S00da4920_Blob*>(&in), reinterpret_cast<S00da4920_Blob*>(&out));''' + s[end:]
    return s
