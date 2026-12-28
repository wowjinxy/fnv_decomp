"""Win32 mapped owners of transform defaults, collision and chain utilities."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit

TREAD = 'src/gamebryo2.2/corelibs/nianimation/bsblendtreadtransfinterpolator.cpp'
ANIM = TREAD.rsplit('/', 1)[0] + '/'
OTHER_CTORS = {
    'bsmultitargettreadtransfcontroller.cpp': '74908e3bbd4540d0c8184759fbb3d6cdec3d3c03cb00bc8ab0c2d76aa3271674',
    'nilookatinterpolator.cpp': 'babaedfb9a517dd533d0fc0e919149ac123fd055955142deecffbc770b3c336d',
    'nimultitargettransformcontroller.cpp': 'd5c332c514135d47211169bf7b5a8d73b91615bb8741f17e5921031cc84eb440',
    'nitransformcontroller_o2_variant.cpp': 'f411c0e76c41909988f013f95642de14a7f9904a6b20a5946aaf569c26a498fa',
    'nitransforminterpolator.cpp': 'fc205eac20dd3bf8d95d699a8bc5684c4df476107c27372b6630e12fb957fc66',
}
GSK = 'src/havok/physics/collide/agent3/predgskagent3/hkppredgskagent3'
CHAIN = 'src/havok/physics/constraintsolver/constraint/chain/hkppoweredchainsolverutil_gs_ehsc_nogs_noehsc_variant'
SPLICE = 'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil'
OBB = 'src/staging/blk_00e40000_od_o2_nood_variant'
KEYS = 'src/staging/blk_00d60000_o2_rtm_variant.cpp'
QUAT = 'src/staging/blk_00d60000_od_o2_gs_nood_nogs_variant.cpp'
TREE = 'src/havok/physics/collide/agent3/bvtree3/hkpbvtreeagent3_rtm_variant.cpp'
SPHERE = 'src/havok/physics/collide/agent/convexagent/spherebox/hkpsphereboxagent_rtm_variant.cpp'

# The other functions in each variant have their own mappings and stay.
EXTRA = {
    GSK + '_gs_nogs_variant.cpp': (
        '00d41860', 'extern "C" int __cdecl Object_ProcessAndReturnValue_00d41860(',
        'cc6e8e6928a70aa5d1473f2aa2263d9083df76e4774fc7894611e6ad62271c9c'),
    CHAIN + '_rtm_variant.cpp': (
        '00df1260', 'extern "C" void __cdecl Object_ProcessEntries_00df1260(',
        'de6bcb110aa5a557e0fbd8174d5bfc5f640f19edfba580763278838d9f1027f2'),
    OBB + '_rtm_variant.cpp': (
        '00e5d010', 'extern "C" void __cdecl _hkMoppObbVirtualMachine_queryAabb(',
        '61ebb8470b6ce93815fa405bcc71e7f68a0e793511becfc186f7c571765ec8d3'),
    KEYS: ('00d6bec0', 'inline void hkQuaternion::UpdateFields_00d6bec0(',
           '37330c395478f1bf8a11afb00ee9f896c9e426537ec9e11d8f7bff3c753b813b'),
}


def checked(text, block, digest):
    if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != digest:
        raise ValueError('Review changed collision variant ' + block[:64])
    return edit(text, block, '')


def transform_owners(text, path):
    if path.startswith(ANIM) and path[len(ANIM):] in OTHER_CTORS:
        name = path[len(ANIM):]
        sig, = (line for line in text.splitlines() if 'NiQuatTransform::NiQuatTransform()' in line)
        text = checked(text, definition(text, sig), OTHER_CTORS[name])
        # The pose builders A2FFE0 and A36100 overwrite every field.
        # A2FBE0 and A36680 instead pass a fresh invalid transform.
        if name == 'nimultitargettransformcontroller.cpp':
            text = edit(text, '''        memcpy(&kTransform.m_kTranslate, &DAT_011a8400, sizeof(NiPoint3));
        memcpy(&kTransform.m_kRotate, &DAT_011f3704, sizeof(NiQuaternion));
        kTransform.m_fScale = DAT_01096b8c;
''', '')
        if name == 'nitransformcontroller_o2_variant.cpp':
            text = edit(text, '''        kTransform.m_kTranslate = DAT_011a8400;
        *reinterpret_cast<QuatWords*>(&kTransform.m_kRotate) = *reinterpret_cast<const QuatWords*>(&DAT_011f3704);
        kTransform.m_fScale = DAT_01096b8c;''',
                        '''        NiQuatTransform initial;
        static_assert(sizeof(kTransform) == sizeof(initial) && sizeof(initial) == 32);
        static_assert(offsetof(QuatXf_00a36680, m_kRotate) == 12 && offsetof(QuatXf_00a36680, m_fScale) == 28);
        memcpy(&kTransform, &initial, sizeof(initial));''')
        return text
    if path == TREAD:
        # A431DA..A43220 inline 494260. All eight components use FF7FFFFF,
        # including the quaternion initialized at FB4B60.
        text = edit(text, '''__forceinline NiQuatTransform::NiQuatTransform()
{
    reinterpret_cast<NiPoint3&>(m_kTranslate) = fnv_00a43160::DAT_011a8400;
    CopyTreadQuaternion(reinterpret_cast<NiQuaternion&>(m_kRotate), fnv_00a43160::DAT_011f3704);
    m_fScale = fnv_00a43160::DAT_01096b8c;
}''', '')
        text = edit(text, '''namespace fnv_00a43160 {
extern const NiPoint3 DAT_011a8400;
extern const NiQuaternion DAT_011f3704;
extern const float DAT_01096b8c;
extern const float DAT_0109696c;
extern const double DAT_01012070;
extern const float DAT_01015f5c;

} // namespace fnv_00a43160''', '#include <float.h>')
        text = edit(text, '    using namespace fnv_00a43160;\n', '')
        text = edit(text, 'extern float DAT_0109696c;', '')
        text = edit(text, 'DAT_0109696c', '(-FLT_MAX)', 2)
        text = edit(text, 'DAT_01012070', '1.0', 2)  # PC uses double for the wrap
        return edit(text, '''    float* __restrict pfOut = (float*)&arResult;
    pfOut[7] = pfOut[4] = pfOut[0] = DAT_01015f5c;''',
                    '    arResult.m_fScale = arResult.qy = arResult.m_kTranslate = -FLT_MAX;')

    if path in EXTRA:
        address, signature, pin = EXTRA[path]
        body = definition(text, signature)
        text = checked(text, body, pin)
        if path == KEYS:
            return edit(text, 'extern const hkQuadReal DAT_01017d20;\n// src: GUESS 0x00d6bec0 (confidence: low)', '')
        return edit(text, '// @fnv 0x' + address, '// Native definition in the mapped owner of 0x' + address)
    if path == GSK + '.cpp':
        # D418B0 forwards four arguments and the registration table also
        # stores D41860 directly. Keep the return of the latter intact.
        text = edit(text, 'extern "C" void __cdecl FUN_00d41860(',
                    'extern "C" int __cdecl Object_ProcessAndReturnValue_00d41860(')
        text = edit(text, '    FUN_00d41860(aiArg1,', '    Object_ProcessAndReturnValue_00d41860(aiArg1,')
        return edit(text, '    tab.p2 = FUN_00d41860;', '    tab.p2 = Object_ProcessAndReturnValue_00d41860;')
    if path == TREE:
        # D2D7D3 and D306E8 use the same aligned read as D6BF4C.
        return edit(text, 'alignas(16) static const hkUint32 DAT_010c44d0[4] =',
                    'alignas(16) extern const hkUint32 DAT_010c44d0[4] =')
    if path == SPHERE:
        return edit(text, '\n    extern const unsigned int DAT_010c44d0[4];', '')
    if path == QUAT:
        # D6BF4C and D6C470 both use the sign bits at 010C44D0.
        text = edit(text, '// @fnv 0x00d6bec0',
                    'static_assert(sizeof(hkQuaternion) == 16 && sizeof(hkVector4) == 16);\n// @fnv 0x00d6bec0')
        text = edit(text, 'extern __m128 DAT_010c44d0;', '')
        return edit(text, 'basis.y = _mm_xor_ps(DAT_010c44d0,',
                    'basis.y = _mm_xor_ps(*reinterpret_cast<const __m128*>(::DAT_010c44d0),')
    if path == SPLICE + '.cpp':
        # E5C370 calls C908C0, keeping the full element size on growth.
        text = edit(text, 'struct S_00e5c370_Alloc;', '')
        text = edit(text, 'void __cdecl hkArrayUtil__reserve(S_00e5c370_Alloc& mem, void* array, int numElem, int sizeElem);',
                    'static_assert(sizeof(S_00e5c370_Elem) == 32 && alignof(S_00e5c370_Elem) == 16);')
        text = edit(text, 'S_00e5c370_Alloc& a,', 'hkMemoryAllocator& a,', 2)
        text = edit(text, 'hkArrayUtil__reserve(a,', 'hkArrayUtil::_reserve(a,')
        return edit(text, 'reinterpret_cast<S_00e5c370_Alloc&>(alloc)', 'alloc')
    if path == SPLICE + '_gs_ehsc_nogs_noehsc_variant.cpp':
        text = checked(text, text[text.index('struct S_00e5c370_Elem'):text.index('__forceinline V4::V4()')],
                       'e907a1c3cc947f3054678e51138f4dc3a3ed171d7aa307205a6bc002b5f56e0e')
        return checked(text, text[text.index('template <>\nvoid hkArrayBase<S_00e5c370_Elem>'):],
                       '23d43a8f9788131aeae331ffd517af562c2505141f92b11b58b3b3511e312aba')
    return text
