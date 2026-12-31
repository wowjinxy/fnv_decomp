"""Win32 normal generation for triangle lists and strips, virtual slot 40."""
from x86_doors import block, edit
from x86_screen_geometry import GEOMETRY, MAIN
from x86_triangle_data import NORMALS

STRIP_NORMALS = MAIN + 'console/nitristripsdata_console.cpp'
POINTS = MAIN + 'console/nipoint3_console.cpp'
UNITIZE = MAIN + 'nigeometrydata_od_variant.cpp'


def triangle_normals(text, path):
    if path == 'include/NiGeometryData.h':
        # 0109BF9C / 0109F2F4 both use _purecall, not an inherited no-op.
        return edit(text, '    virtual void vf40();', '''    virtual void RecalculateNormals() = 0;
    void EnsureNormals(bool);''')
    if path == 'include/NiParticlesData.h':
        # 010A05E4, 010A09BC, 010BE254 and 010C07EC all use 00A29680.
        return edit(text, '    virtual void vf41(unsigned short);',
                    '    void RecalculateNormals() override {}\n    virtual void vf41(unsigned short);')
    if path == 'include/NiTriShapeData.h':
        return edit(text, '    void EnsureNormals(bool bInitialize);\n    void RecalculateNormals();',
                    '    void RecalculateNormals() override;')
    if path == 'include/NiTriStripsData.h':
        return edit(text, '    void EnsureNormals(int aiNumVertices);\n    void GenerateNormals();',
                    '    void RecalculateNormals() override;')
    if path == MAIN + 'nigeometry.cpp':
        return edit(text, 'm_spModelData.m_pObject->vf40();', 'm_spModelData.m_pObject->RecalculateNormals();')
    if path == GEOMETRY:
        text = block(text, 'struct GeomNormals : public NiGeometryData', '    unsigned int uiMul = 1;', '''
// 00A669F0 allocates all three NBT planes together.
void NiGeometryData::EnsureNormals(bool bZero)
{
''')
        text = edit(text, 'void __cdecl FUN_00ec61c0(void* dst, int value, unsigned int size);', '#include <cstring>')
        return edit(text, 'FUN_00ec61c0(m_pkNormal, 0,', 'std::memset(m_pkNormal, 0,')
    if path in (NORMALS, STRIP_NORMALS):
        text = edit(text, '__declspec(noalias) void __cdecl NiPoint3_UnitizeVector(NiPoint3& kPt);', '')
        text = edit(text, 'NiPoint3_UnitizeVector(', 'NiPoint3::NiPoint3_UnitizeVector(')
        if path == NORMALS:
            return block(text, '    // Slot 42 returns the triangle count;',
                         '    for (unsigned short i = 0; i < usTriangleCount;',
                         '    unsigned short usTriangleCount = GetNumTriangles();\n')
        text = edit(text, 'void NiTriStripsData::GenerateNormals()', 'void NiTriStripsData::RecalculateNormals()')
        return edit(text, 'EnsureNormals(1);', 'EnsureNormals(true);')
    if path == POINTS:
        return edit(text, 'void NormalizePoints(NiPoint3* pElementBuffer,',
                    'void NiPoint3::NormalizePoints(NiPoint3* pElementBuffer,')
    if path == UNITIZE:
        text = edit(text, '#include "NiPoint3Sqrt.h"', '#include "NiPoint3.h"\n#include "NiPoint3Sqrt.h"')
        text = edit(text, 'void NiPoint3_UnitizeVector(float* v)',
                    'void NiPoint3::NiPoint3_UnitizeVector(NiPoint3& v)')
        for i, axis in enumerate('xyz'):
            text = edit(text, f'v[{i}]', 'v.' + axis, 2)
        return text
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = edit(text, 'void __cdecl NormalizePoints(NiPoint3*, unsigned int, unsigned int);', '')
        return edit(text, 'NormalizePoints(dst', 'NiPoint3::NormalizePoints(dst', 4)
    if path == 'src/staging/blk_008c0000_od.cpp':
        text = edit(text, 'void NiPoint3_UnitizeVector(NiPoint3&);', '')
        return edit(text, 'NiPoint3_UnitizeVector(', 'NiPoint3::NiPoint3_UnitizeVector(', 3)
    return text
