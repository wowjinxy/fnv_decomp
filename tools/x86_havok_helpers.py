"""Win32 single providers for three verified Havok helpers."""
from x86_doors import block, edit
from x86_curve_owners import definition

SHAPE = 'src/havok/common/base/math/vector/hkvector4.cpp'
CAST = 'src/staging/blk_00c60000_o2.cpp'
SOCKET = 'src/havok/common/base/system/io/socket/bsd/hkbsdsocket.cpp'
STRING = 'src/staging/blk_00d60000_o2.cpp'
SCAN = 'src/havok/common/internal/misc/hksystemtime_gs_nogs_rtm_variant.cpp'
LIST = 'src/havok/common/internal/misc/hksystemtime_rtm_variant.cpp'
RAY = 'src/staging/blk_00e20000_o2_rtm_variant.cpp'
RAY_HEADER = '#include "fnv_win32_ray_similarity.h"\n'
COLLAPSE = ('src/havok/physics/utilities/collide/shapeutils/collapsetransform/'
            'hkptransformcollapseutil_ehsc_noehsc_variant.cpp')
PULLEY = ('src/havok/physics/utilities/visualdebugger/viewer/dynamics/constraint/drawer/'
          'hkppulleydrawer_rtm_variant.cpp')
CURVE_VARIANT = 'src/staging/blk_00e40000_o2_gs_nogs_variant_rtm_variant.cpp'
VECTOR_CTOR = 'hkVector4::hkVector4(float x, float y, float z, float w)'


def havok_helpers(text, path):
    # D739F0 packs mapped box extents into x/y/z with +0 in w. DE6550
    # also constructs four lanes. The E40000 variant has no caller.
    if path == COLLAPSE:
        return edit(text, '__forceinline ' + VECTOR_CTOR,
                    'static_assert(sizeof(hkVector4) == 16 && alignof(hkVector4) == 16);\n' + VECTOR_CTOR)
    if path == PULLEY:
        return edit(text, 'inline ' + VECTOR_CTOR + '\n{\n    m_vComponents = _mm_setr_ps(x, y, z, w);\n}\n', '')
    if path == CURVE_VARIANT:
        return edit(text, '__declspec(noinline) hkVector4::hkVector4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}\n', '')
    if path == SHAPE:
        # C6EB00 calls the out-of-line C6EAD0 routine, not a local clone.
        text = block(text, '__declspec(noinline) void* __cdecl GetValidatedPointer(',
                     'void __cdecl ComputeInverseLengths(', '''static_assert(offsetof(BoundingVolumeNode, type) == 0xc);
static_assert(offsetof(BoundingVolumeNode, f34) == 0x34);
void* __cdecl GetValidatedPointer(void*);
''')
    if path == SOCKET:
        text = edit(text, definition(text, 'inline hkStringBuf& hkStringBuf::operator=(const char* s)'), '')
    if path == STRING:
        text = edit(text, 'self->FUN_00d61c10(str.cString());', '*self = str.cString();')
    if path == SCAN:
        text = block(text, 'struct __declspec(align(16)) FNV_Vec4\n', 'struct E29Src\n',
                     RAY_HEADER)
        text = block(text, 'struct FUN_00e29920_shell;', 'extern "C" void Runtime_ProcessEntries_00e29a10', '')
        text = block(text, 'static __forceinline LocalM128 dot3(', 'static __forceinline LocalM128 normalizeVector(', '')
        text = edit(text, '00e29920(&va, &vb, &nrm1, &va2, &vb2, &nrm2,', '00e29920(va, vb, nrm1, va2, vb2, nrm2,')
    if path == LIST:
        text = block(text, '// src: GUESS 0x00e29920', '// @fnv 0x00e29cd0', RAY_HEADER)
        text = edit(text, '00e29920(from, to, dir, from1, to1, dir1, cosVariance,',
                    '''00e29920(RayComponents(from), RayComponents(to), RayComponents(dir),
                                 RayComponents(from1), RayComponents(to1), RayComponents(dir1), cosVariance,''')
    if path == RAY:
        text = edit(text, 'namespace RaySimilarityMath {', RAY_HEADER + 'namespace RaySimilarityMath {')
        text = block(text, 'extern "C" bool __cdecl Object_ProcessAndReturnValue_00e29920(',
                     '    if (float(c.dot3(f)) < g)', '''static RayVector ray(const FNV_Vec4& src)
{
    RayVector v;
    static_assert(sizeof(v.q) == sizeof(src));
    std::memcpy(&v.q, &src, sizeof(src));
    return v;
}
}
extern "C" bool __cdecl Object_ProcessAndReturnValue_00e29920(
    const FNV_Vec4& start, const FNV_Vec4& end, const FNV_Vec4& normal,
    const FNV_Vec4& start2, const FNV_Vec4& end2, const FNV_Vec4& normal2, float g, float h)
{
    using namespace RaySimilarityMath;
    const auto c = ray(normal), f = ray(normal2);
''')
        text = edit(text, '    da.setSub(d, a);\n    db.setSub(e, b);',
                    '    da.setSub(ray(start2), ray(start));\n    db.setSub(ray(end2), ray(end));')
        if not text.rstrip().endswith('return true;\n}\n\n}'):
            raise ValueError('Unexpected code after E29920')
        text = text.rstrip()[:-1]
    return text
