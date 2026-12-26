"""Win32 Havok finite checks and the three- and four-lane length predicates."""

BASE = 'src/havok/common/base/math/'
GEO = 'src/havok/common/internal/geometryprocessing/'
OWNER = 'src/fallout/ai/actor_o2_variant.cpp'
VECTOR = BASE + 'vector/hkvector4.cpp'
NORMAL = BASE + 'vector/hkvector4_gs_ehsc_nogs_noehsc_variant.cpp'
MATRIX = BASE + 'matrix/hkmatrix3.cpp'
TRANSFORM = BASE + 'matrix/hktransform.cpp'
ROTATION = 'src/staging/blk_00ca0000_o2.cpp'
QUAT = BASE + 'quaternion/hkquaternion.cpp'
MAPPER = 'src/staging/blk_00ce0000_o2.cpp'
HULL = GEO + 'convexhull/hkgpconvexhull_gs_ehsc_nogs_noehsc_variant.cpp'
MESH = GEO + 'mesh/hkgpmesh.cpp'
EDGE = GEO + 'mesh/hkgpmesh_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'


def port_vector_checks(source, path):
    def sub(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review vector checks in {path}: {old[:70]}')
        source = source.replace(old, new)

    def block(begin, end, new=''):
        a = source.index(begin)
        sub(source[a:source.index(end, a)], new)

    header = '#include "fnv_win32_vector_checks.h"\n'
    if path in (OWNER, VECTOR):
        if path == OWNER:
            sub('float value = src[i];\n            unsigned int bits = *(const unsigned int*)&value;',
                'unsigned int bits;\n            memcpy(&bits, src + i, sizeof(bits));')
            first, last, lanes, addr = 'struct HkFloatCheck\n', 'extern int DAT_01267b70;', 4, '00c7f500'
        else:
            first, last, lanes, addr = '// CheckFloatsFinite (0x00c7f4e0', '#include <xmmintrin.h>', 3, '00c7f4e0'
        block(first, last, f'''// @fnv 0x{addr}
hkBool* __fastcall VectorCheckFinite{lanes}(const hkVector4* vector, VectorBoolResult result)
{{
    float coordinates[{lanes}];
    memcpy(coordinates, vector, sizeof(coordinates));
    S00c7f4a0_Call(reinterpret_cast<unsigned char*>(result.value), coordinates, {lanes});
    return result.value;
}}

''')
    elif path == NORMAL:
        block('extern const double DAT_01012070;', '// @fnv 0x00c7f520')
        sub('lenSq - DAT_01012070', 'lenSq - 1.0', 2)
    elif path == MATRIX:
        block('struct CD4AF0Bool\n', '#include "../../../../../../include/hkMatrix3.h"')
        for i in range(3):
            sub(f'reinterpret_cast<const CD4AF0Vector4&>(m_kColumn{i}).IsStreamValid()',
                f'FnvHavok::finite3(m_kColumn{i})')
    elif path == TRANSFORM:
        block('// The shared vector does not yet declare this method;', '// @fnv 0x00cb2110',
              '''#include "hkRotation.h"
struct S_cb2110_Foo {
    hkRotation rotation;
    hkVector4 translation;
    bool* __thiscall hkTransform_isOk(bool* result);
};
static_assert(offsetof(S_cb2110_Foo, translation) == 0x30 && sizeof(S_cb2110_Foo) == 0x40);

''')
        block('    bool value1;\n    bool value2;', '\n}',
              '''    *result = FnvHavok::finite3(translation) && rotation.isOk();
    return result;''')
    elif path == ROTATION:
        sub('void __stdcall isOk_00cd4af0(int a1);', '''#include "hkRotation.h"
#include "hkMatrix3.h"
__forceinline hkMatrix3::hkMatrix3() {}
static_assert(sizeof(hkMatrix3) == sizeof(hkRotation));''')
        # CB2D70 delegates to CD4AF0 on the same three columns, not the
        # separate CB2E70 orthonormality predicate. Avoid aliasing the classes.
        block('unsigned int __stdcall hkRotation_isOk(unsigned int uiValue)', '\n}',
              '''hkBool hkRotation::isOk() const
{
    hkMatrix3 m;
    m.m_kColumn0.m_vComponents = m_kColumn0.m_vComponents;
    m.m_kColumn1.m_vComponents = m_kColumn1.m_vComponents;
    m.m_kColumn2.m_vComponents = m_kColumn2.m_vComponents;
    return m.isOk_00cd4af0();''')
    elif path == QUAT:
        block('struct FUN_00cb24c0_cls\n', '// @fnv 0x00cb24c0', '#include "fnv_win32_quat_check.h"\n')
        sub('::hkQuaternion_isOk(unsigned char* apResult)', '::hkQuaternion_isOk(unsigned char* apResult) const')
        sub('    hkVector4_isOk4(apResult);', '''    hkBool valid;
    *apResult = *VectorCheckFinite4(&vector, {&valid});
    const __m128 m_00 = vector.m_vComponents;''')
    elif path == MAPPER:
        block('struct FnvSpawnedObject;', '// @fnv 0x00ce2a00', '''#include "fnv_win32_quat_check.h"
struct FnvSpawnedObject {
    hkVector4 translation;
    FUN_00cb24c0_cls rotation;
    hkVector4 scale;
};
static_assert(offsetof(FnvSpawnedObject, rotation) == 0x10);
static_assert(offsetof(FnvSpawnedObject, scale) == 0x20);
static_assert(sizeof(FnvSpawnedObject) == 0x30);

''')
        sub('extern "C" bool __cdecl hkaSkeletonMapper_checkTransform(int type, const FnvSpawnedObject* q);', '')
        block('bool __cdecl hkaSkeletonMapper_checkTransform(int type, FnvSpawnedObject* q)', '\n}',
              '''extern "C" bool __cdecl hkaSkeletonMapper_checkTransform(int type, const FnvSpawnedObject* q)
{
    unsigned char result;
    return *q->rotation.hkQuaternion_isOk(&result) &&
           FnvHavok::finite3(q->translation) && FnvHavok::finite3(q->scale);''')
    elif path in (HULL, MESH, EDGE):
        # Include *after* the unit's hkVector4 configuration macros.
        marker = '#include "../../../../../../include/hkVector4.h"'
        pos = source.index(marker) + len(marker)
        source = source[:pos] + '\n#include "fnv_win32_normalized.h"' + source[pos:]
        if path == HULL:
            sub('    HullBool* FUN_00c7f520(HullBool* out, float eps);', '')
            sub('                HullBool res;\n                if (other->FUN_00c7f520(&res, 1e-4f)->m_cBooleanValue != 0)',
                '                if (FnvHavok::normalized3(*other, 1e-4f))')
            sub('    unsigned char* FUN_00c7f520(unsigned char*,float) const;', '')
            sub('if (*(unsigned char*)plane.FUN_00c7f520(&av.validity.valid,DAT_010141cc))',
                'av.validity.valid = FnvHavok::normalized3(plane, DAT_010141cc);\n            if (av.validity.valid)')
        elif path == EDGE:
            block('// Preserve the original ECX vector and stack-passed return buffer', 'struct S00e19d60_Vertex')
            block('        S00e19d60_Bool normalized;', '\n        {',
                  '        if (FnvHavok::normalized3(plane, 0.0001f))')
        else:
            sub('    char* FUN_00c7f520(char* out, float tolerance);',
                '''    char* isNormalized3(char* out, float tolerance) const {
        *out = FnvHavok::normalized3(*this, tolerance);
        return out;
    }''')
            sub('normal.FUN_00c7f520(', 'normal.isNormalized3(', 2)
            sub('    bool* FUN_00c7f520(bool*,float);', '    float lanes[4];')
            sub('    int unk24,unk28,unk2c,unk30,unk34,unk38,unk3c;', '    int unk30,unk34,unk38,unk3c;')
            sub('template<> void ZArray<ZNode*>::append', '''static_assert(offsetof(ZNode, unk20) == 0x20 && offsetof(ZNode, unk40) == 0x40);
template<> void ZArray<ZNode*>::append''')
            sub('bool ok;\n            if(*node->unk20.FUN_00c7f520(&ok,DAT_010141cc))',
                'if(FnvHavok::normalized3(node->unk20, DAT_010141cc))')
            block('// The unit\'s normalization test binds', 'static __forceinline float meshVectorSquaredLength',
                  '''static __forceinline GateE10* meshVectorIsNormalized3(const hkVector4& vector, GateE10& result, float epsilon) {
    result.value = FnvHavok::normalized3(vector, epsilon);
    return &result;
}
''')
            sub('QhkBool FUN_00c7f520(QhkReal eps=1e-4f)const throw();', '')
            for receiver in ('t', 'e.link().triangle()'):
                sub(f'{receiver}->m_kTriangleNormal.FUN_00c7f520(1e-4f)',
                    f'FnvHavok::normalized3({receiver}->m_kTriangleNormal, 1e-4f)')
            sub('    S_e1ce10_Bool FUN_00c7f520(float eps) const throw();', '')
            sub('!plane.FUN_00c7f520(1e-4f)', '!FnvHavok::normalized3(plane, 1e-4f)')
            sub('    const char* FUN_00c7f520(void* a, float c);', '')
            block('                bool c;\n                const char* ptot = tri->m_kTriangleNormal.FUN_00c7f520',
                  '                    Vec4A dot;', '''                if (FnvHavok::normalized3(tri->m_kTriangleNormal, DAT_010141cc)) {
''')
        if 'FUN_00c7f520(' in source:
            raise ValueError(f'Unreviewed normalization in {path}')
        return source
    else:
        return source
    return header + source
