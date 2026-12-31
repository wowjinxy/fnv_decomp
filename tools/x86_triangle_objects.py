"""Win32 triangle scene objects, distinct from the streamable geometry data."""

import re

from x86_doors import block, edit
from x86_scene_state import NI, TEARDOWN


_CLASSES = {
    'NiTriBasedGeom': 'NiGeometry',
    'NiTriShape': 'NiTriBasedGeom',
    'NiScreenElements': 'NiTriShape',
}

_INCLUDES = '''#include "NiViewerStrings.h"
#include "NiRTTI.h"
'''


def _identity(cls):
    parent = _CLASSES[cls]
    return f'''
static_assert(sizeof({cls}) == 0xc4, "{cls} allocation");
{cls}::{cls}() = default;
{cls}::~{cls}() = default;

const NiRTTI* {cls}::GetRTTI() const
{{
    return &ms_kRTTI;
}}

void {cls}::GetViewerStrings(NiViewerStringsArray* strings)
{{
    {parent}::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
}}
'''


def _header(text, cls):
    # The five stream/equality slots are jump chains to NiGeometry, not new bodies.
    text = block(text, '    virtual void LoadBinary(NiStream& stream);',
                 '    virtual void GetViewerStrings(', '')
    extra = ''
    if cls == 'NiTriBasedGeom':
        text = edit(text, '    virtual void ReplaceModelData(NiGeometryData* data);\n', '')
        text = edit(text, 'NiPoint3** b, NiPoint3** c);', 'NiPoint3** b, NiPoint3** c) = 0;')
    elif cls == 'NiTriShape':
        extra = '    explicit NiTriShape(NiTriShapeData* data);\n'
    else:
        extra = '    NiObject* MakeClone(CloningProcess& process) override;\n'
        text = edit(text, '    void __fastcall FUN_00a89760();\n', '')
        text = edit(text, '    NiScreenElements* __thiscall FUN_00a87830(unsigned int flags);\n', '')
    destructor = f'    virtual ~{cls}();'
    return edit(text, destructor, f'    static const NiRTTI ms_kRTTI;\n    {cls}();\n' + extra + destructor)


def triangle_objects(text, path):
    if path.startswith('include/') and path.endswith('.h') and path[8:-2] in _CLASSES:
        return _header(text, path[8:-2])
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiScreenElements.h"\n' + text + ''.join(
            f'\nconst NiRTTI {cls}::ms_kRTTI("{cls}", &{parent}::ms_kRTTI);\n'
            for cls, parent in _CLASSES.items())
    if path == NI + 'nitribasedgeom_iso_variant.cpp':
        text = block(text, 'extern "C" unsigned int DAT_0109ed94;', 'struct FUN_00a59f90_holder', '')
        text = block(text, 'extern GlobalObjectO2_00a7b610 g_011f5b70;', 'namespace LineLoadEntry {',
                     _identity('NiTriBasedGeom') + '''
NiTriBasedGeom* NiTriBasedGeom::IsTriBasedGeometry() const
{
    return const_cast<NiTriBasedGeom*>(this);
}

// 00A9B140
void NiTriBasedGeom::CopyMemberData(NiTriBasedGeom* dest, CloningProcess* process)
{
    NiGeometry::CopyMemberData(dest, process);
}

''')
        text = edit(text, '    void FUN_00a80680(NiGeometryData*);\n', '')
        return _INCLUDES + '#include "NiTriBasedGeom.h"\n' + edit(
            text, '    FUN_00a80680(pkModelData);', '    NiGeometry::ReplaceModelData(pkModelData);')
    if path == NI + 'nitrishape.cpp':
        text = block(text, 'void __fastcall FUN_00a89760(void* pThis);', '// @fnv 0x00a74600', '')
        text = block(text, '// NiTriShape and NiTriBasedGeom lack shared default-constructor declarations.',
                     'void NiTriShape::GetTrianglePoints(', _identity('NiTriShape') + '''
// 00A74480
NiTriShape::NiTriShape(NiTriShapeData* data) : NiTriBasedGeom(data) {}

NiTriShape* NiTriShape::IsTriShape() const
{
    return const_cast<NiTriShape*>(this);
}

// 00A744C0
void NiTriShape::CopyMemberData(NiTriShape* dest, CloningProcess* process)
{
    NiTriBasedGeom::CopyMemberData(dest, process);
}

// 00A744D0
NiObject* NiTriShape::CreateObject()
{
    return new NiTriShape;
}

// 00A74560
''')
        return _INCLUDES + block(text, 'namespace fnv_00a74690 {',
                                 'extern void __cdecl NiParticleMeshes_CopyMembers();', '')
    if path == NI + 'niscreenelements_o2_variant.cpp':
        if re.findall(r'// @fnv 0x([0-9a-f]+)', text) != [
                '00a87800', '00a87830', '00a878b0', '00a87810', '00a87860']:
            raise ValueError('unexpected screen element unit')
        return _INCLUDES + '#include "NiScreenElements.h"\n' + _identity('NiScreenElements') + '''
// 00A877A0
NiObject* __cdecl NiScreenElements_CreateObject()
{
    return new NiScreenElements;
}

// 00A87810
NiScreenElements::NiScreenElements(NiScreenElementsData* data) : NiTriShape(data) {}

// 00A87860
NiObject* NiScreenElements::MakeClone(CloningProcess& process)
{
    auto* clone = new NiScreenElements;
    NiTriShape::CopyMemberData(clone, &process);
    return clone;
}
'''
    if path == TEARDOWN:
        return block(text, 'extern const void* DAT_0109e984;', 'extern int DAT_011f5b84;', '')
    if path == NI + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl NiScreenElements_CreateObject();',
                    'NiObject* __cdecl NiScreenElements_CreateObject();')
        text = edit(text, 'void __cdecl CreateNiTriShapeX();\n', '')
        text = edit(text, 'FUN_00a64900("NiScreenElements", NiScreenElements_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenElements", NiScreenElements_CreateObject);')
        return '#include "NiTriShape.h"\n' + edit(
            text, 'FUN_00a64900("NiTriShape", CreateNiTriShapeX);',
            'NiStream::RegisterObjectLoader("NiTriShape", NiTriShape::CreateObject);')
    return text
