"""Restore the shared Win32 geometry comparison and viewer chains (slots 23/24)."""
from x86_doors import block, edit
from x86_screen_geometry import GEOMETRY, SCREEN, MAIN
from x86_triangle_data import BASE, SHAPE, STRIPS


def geometry_comparison(text, path):
    if path in ('include/NiGeometryData.h', 'include/NiTriBasedGeomData.h',
                'include/NiTriShapeData.h', 'include/NiTriStripsData.h'):
        extra = '    void GetViewerStrings(NiViewerStringsArray*) override;\n'
        if path != 'include/NiTriStripsData.h':
            extra += '    bool IsEqual(NiObject*) const override;\n'
        return edit(text, '    virtual void LoadBinary(NiStream&);',
                    extra + '    virtual void LoadBinary(NiStream&);')
    if path == GEOMETRY:
        text = block(text, 'struct GeometryEquality : NiGeometryData', '    if (!NiObject::IsEqual(pkObject))',
                     '''// 00A67840: preserve even the asymmetric color/texture presence test.
bool NiGeometryData::IsEqual(NiObject* pkObject) const
{
''')
        text = edit(text, 'static_cast<BoundEquality*>(&m_kBound)', 'static_cast<const BoundEquality*>(&m_kBound)')
        text = block(text, '#define FNV_GEOM_SP(p)', '    return true;\n}', '''    auto* left = m_spAdditionalGeomData.m_pObject;
    auto* right = pkData->m_spAdditionalGeomData.m_pObject;
    if (left ? !right || !left->IsEqual(right) : right != nullptr)
        return false;
''')
        text = block(text, 'struct BoundVal\n', '    char* pValue;\n    pValue = NiViewerStrings_NiGetViewerString_Title',
                     '''// 00A688B0
void NiGeometryData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);
''')
        text = edit(text, 'AppendValue(pkStrings, pValue);', 'AppendViewerString(*pkStrings, pValue);', 13)
        text = edit(text, 'iNBTMethod = m_usTrianglePoints & 0xf000;', 'iNBTMethod = m_usDataFlags & 0xf000;')
        text = edit(text, 'usNumTextureSets = (unsigned short)(m_usTrianglePoints & 1);',
                    'usNumTextureSets = (unsigned short)(m_usDataFlags & 1);')
        text = edit(text, 'AddObj* pAddObj = m_spAdd;', 'auto* pAddObj = m_spAdditionalGeomData.m_pObject;')
        return edit(text, 'pAddObj->RegisterFieldArray(pkStrings);', 'pAddObj->GetViewerStrings(pkStrings);')
    if path == MAIN + 'niparticlesdata.cpp':
        return block(text, 'struct GeometryEquality : NiGeometryData',
                     '    NiParticlesData* other = static_cast<NiParticlesData*>(apOther);',
                     '''// 00A96A30 calls 00A67840 before comparing radii and active data.
bool NiParticlesData::IsEqual(NiObject* apOther) const
{
    if (!NiGeometryData::IsEqual(apOther))
        return false;
''')
    if path == BASE:
        text = block(text, '// The shared classes do not declare their viewer-string overrides yet.',
                     '// @fnv 0x00a8a990', BASE_VIEWER)
        return block(text, 'void GeometryDataIsEqual();', '// @fnv 0x00a8a9b0', '''// 00A8A9C0
bool NiTriBasedGeomData::IsEqual(NiObject* object) const
{
    return NiGeometryData::IsEqual(object) &&
           m_usTriangles == static_cast<NiTriBasedGeomData*>(object)->m_usTriangles;
}

''')
    if path == SHAPE:
        text = block(text, 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);',
                     'template <class T> inline void SaveBinS', SHAPE_VIEWER)
        text = block(text, 'bool __cdecl MatchesTriangleCount();',
                     '    if (m_uiTriListLength != pkOther->m_uiTriListLength)', '''// 00A7B7E0
bool NiTriShapeData::IsEqual_00a7b7e0(const NiTriShapeData* other)
{
    return NiTriShapeData::IsEqual(const_cast<NiTriShapeData*>(other));
}

bool NiTriShapeData::IsEqual(NiObject* object) const
{
    if (!NiTriBasedGeomData::IsEqual(object))
        return false;
    auto* pkOther = static_cast<NiTriShapeData*>(object);
''')
        return text
    if path == STRIPS:
        text = block(text, 'class StripViewerArray\n', 'namespace fnv_00a761c0', STRIP_VIEWER)
        text = block(text, '// The base comparison at 0x00a8a9c0', 'bool NiTriStripsData::IsEqual(', '')
        return edit(text, '((TriangleCountComparison*)this)->MatchesTriangleCount(pkObject)',
                    'NiTriBasedGeomData::IsEqual(pkObject)')
    if path == SCREEN:
        text = block(text, 'struct TriShapeViewerStrings : NiTriShapeData', '#include "NiViewerStrings.h"', '')
        text = edit(text, 'static_cast<TriShapeViewerStrings*>(static_cast<NiTriShapeData*>(this))->AppendViewerStrings(pkStrings);',
                    'NiTriShapeData::GetViewerStrings(pkStrings);')
        return edit(text, 'const_cast<NiScreenElementsData*>(this)->NiTriShapeData::IsEqual_00a7b7e0(pkOther)',
                    'NiTriShapeData::IsEqual(pkObject)')
    return text


BASE_VIEWER = r'''
#include "NiViewerStrings.h"
// 00A8AAB0
void NiTriBasedGeomData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiGeometryData::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usTriangles", m_usTriangles));
}

'''

SHAPE_VIEWER = r'''
#include "NiViewerStrings.h"
// 00A7BD60
void NiTriShapeData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiTriBasedGeomData::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiTriListLength", m_uiTriListLength));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_pusTriList", m_pusTriList));
}

'''

STRIP_VIEWER = r'''
#include "NiViewerStrings.h"
// 00A76430
void NiTriStripsData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiTriBasedGeomData::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usStrips", m_usStrips));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_pusStripLengths", m_pusStripLengths));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_pusStripLists", m_pusStripLists));
}

'''
