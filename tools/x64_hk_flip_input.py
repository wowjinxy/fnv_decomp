"""Win32 DA4920 flips the agent pair and calls CB21E0 on its embedded pose."""
from x64_hk_transformed import PROCESS
from x64_hk_relative import TRANSFORM

FLIP = PROCESS.replace('_rtm_variant.cpp', '.cpp')
MATRIX = TRANSFORM.replace('hktransform.cpp', 'hkmatrix3.cpp')
CHAIN = 'src/havok/physics/constraintsolver/constraint/chain/hkpchainbuildjacobian.cpp'
AABB = 'src/havok/common/base/types/geometry/aabb/hkaabbutil.cpp'
BOX = 'src/havok/common/internal/convexhull/hkgeometryutility_rtm_variant.cpp'
TREE_AGENT = 'src/havok/physics/collide/agent3/bvtree3/hkpbvtreeagent3.cpp'


def port_flip_input(s, path):
    def replace(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    if path == AABB:
        replace('    void hkTransform_setInverse(const hkMotionStateq* t);', '')
        replace('out->m_info.hkTransform_setInverse(motionState);', '''static_assert(offsetof(hkMotionStateq, m_kMotionTransform) == 0);
    static_assert(offsetof(SweptTransformSamples, m_info) == 0x160);
    static_assert(sizeof(hkTransformq) == 64 && offsetof(hkTransformq, m_vTranslation) == 48);
    static_assert(alignof(hkTransformq) == 16);
    reinterpret_cast<hkTransform&>(out->m_info.m_frame).SetConjugate(
        reinterpret_cast<const hkTransform&>(motionState->m_kMotionTransform));''')
        return s
    if path == BOX:
        replace('    void hkTransform_setInverse(const ObbXf* t) throw();', '')
        replace('output.hkTransform_setInverse(&inverse);', '''static_assert(sizeof(ObbXf) == 64 && alignof(ObbXf) == 16 && offsetof(ObbXf, c3) == 48);
    reinterpret_cast<hkTransform&>(output).SetConjugate(reinterpret_cast<const hkTransform&>(inverse));''')
        replace('inverse.hkTransform_setInverse(&output);',
                'reinterpret_cast<hkTransform&>(inverse).SetConjugate(reinterpret_cast<const hkTransform&>(output));')
        return '#include "hkTransform.h"\ntypedef __m128 LocalM128;\n' + s
    if path == TREE_AGENT:
        replace('    void hkTransform_setInverse(void* t);', '')
        replace('loc.hkTransform_setInverse(input + 0x20);', '''static_assert(sizeof(S00d2d890_Local) == 64 && alignof(S00d2d890_Local) == 16);
    reinterpret_cast<hkTransform&>(loc).SetConjugate(*reinterpret_cast<const hkTransform*>(input + 0x20));''')
        return '#include "hkTransform.h"\n' + s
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
