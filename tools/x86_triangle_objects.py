"""Win32 triangle scene objects, distinct from the streamable geometry data."""

import re

from x86_doors import block, edit
from x86_scene_state import NI, TEARDOWN


_CLASSES = {
    'NiTriBasedGeom': 'NiGeometry',
    'NiTriShape': 'NiTriBasedGeom',
    'NiTriStrips': 'NiTriBasedGeom',
    'NiScreenElements': 'NiTriShape',
    'NiScreenGeometry': 'NiTriShape',
}

_INCLUDES = '''#include "NiViewerStrings.h"
#include "NiRTTI.h"
'''


def _identity(cls):
    parent = _CLASSES[cls]
    spec = ' throw()' if cls == 'NiTriStrips' else ''
    return f'''
static_assert(sizeof({cls}) == 0xc4, "{cls} allocation");
{cls}::{cls}(){spec} = default;
{cls}::~{cls}(){spec} = default;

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
    if path == 'include/NiScreenGeometry.h':
        return edit(text, '    virtual ~NiScreenGeometry();', '''    NiScreenGeometry();
    ~NiScreenGeometry() override;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;''')
    if path == NI + 'nioldscreenspace.cpp':
        text = block(text, 'extern NiRTTI g_011f5e5c;', 'extern NiRTTI g_011f5e64;',
                     _identity('NiScreenGeometry') + '''
// 00A8FF80
NiObject* __cdecl NiScreenGeometry_CreateObject()
{
    return new NiScreenGeometry;
}

''')
        text = block(text, 'namespace fnv_00a90040 {', 'extern "C" void* NiScreenGeometryData_ms_RTTI;', '')
        text = block(text, 'struct Caller74690', 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(', '')
        return _INCLUDES + block(text, 'class NiPSysBaseA90', 'inline void SaveRaw(', '''
// 00A90070
NiObject* NiScreenGeometry::MakeClone(CloningProcess& process)
{
    auto* clone = new NiScreenGeometry;
    NiTriShape::CopyMemberData(clone, &process);
    return clone;
}

''')
    if path == 'include/NiTriStrips.h':
        return '#include "NiGeometryData.h"\n' + edit(
            text, '    NiTriStrips() throw();', '''    NiTriStrips() throw();
    NiTriStrips(unsigned short, NiPoint3*, NiPoint3*, NiColorA*, NiPoint2*, unsigned short,
                NiGeometryData__DataFlags, unsigned short, unsigned short, unsigned short*, unsigned short*);
    static const NiRTTI ms_kRTTI;
    static NiObject* CreateObject();
    const NiRTTI* GetRTTI() const override;
    NiTriStrips* IsTriStrips() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void RenderImmediate(NiRenderer*) override;
    void RenderWithRenderer(NiRenderer*) override;
    void GetTrianglePoints(unsigned short, NiPoint3**, NiPoint3**, NiPoint3**) override;''')
    if path.startswith('include/') and path.endswith('.h') and path[8:-2] in _CLASSES:
        return _header(text, path[8:-2])
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiScreenElements.h"\n#include "NiScreenGeometry.h"\n#include "NiTriStrips.h"\n' + text + ''.join(
            f'\nconst NiRTTI {cls}::ms_kRTTI("{cls}", &{parent}::ms_kRTTI);\n'
            for cls, parent in _CLASSES.items())
    if path == 'src/staging/blk_00c00000_o2.cpp':
        # C1A5A0 is the TallGrassTriStrips viewer. Qualify the parent call
        # explicitly: virtual dispatch here would re-enter the derived viewer.
        return _INCLUDES + '#include "NiTriStrips.h"\n' + block(
            text, 'class NiTriStrips;\nvoid __fastcall AppendString(NiTriStrips*, void*, StrArr*);',
            'struct FUN_00c1a680_class', '''
struct TallGrassStripViewer : NiTriStrips
{
    unsigned short m_instanceCount;
    NiBound m_bound;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
static_assert(offsetof(TallGrassStripViewer, m_instanceCount) == 0xc4);
static_assert(offsetof(TallGrassStripViewer, m_bound) == 0xc8);

void TallGrassStripViewer::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiTriStrips::GetViewerStrings(strings);
    AppendViewerString(*strings, m_bound.GetViewerString_00a7fb20("pLocalBound"));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("instance count", m_instanceCount));
}

''')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        text = block(text, 'extern int DAT_0109cd44;\n\n// Allocates 0xc4 bytes, constructs a NiTriStrips',
                     'struct FUN_00a72ca0_Class', '')
        return block(text, 'struct FUN_00a75dc0_cls', 'struct FUN_00a72550_Class', '')
    if path == NI + 'nitristrips.cpp':
        text = block(text, 'extern unsigned int DAT_0109ed94;', '// Allocates 0xc4 bytes, constructs a NiGeometry',
                     _identity('NiTriStrips') + '''
// 00A71C40
NiTriStrips::NiTriStrips(unsigned short vertices, NiPoint3* positions, NiPoint3* normals,
                         NiColorA* colors, NiPoint2* textures, unsigned short sets,
                         NiGeometryData__DataFlags flags, unsigned short triangles,
                         unsigned short count, unsigned short* lengths, unsigned short* indices)
    : NiTriBasedGeom(new NiTriStripsData(vertices, positions, normals, colors, textures,
                                        sets, flags, triangles, count, lengths, indices)) {}

// 00A71CC0
NiTriStrips::NiTriStrips(NiTriStripsData* data) : NiTriBasedGeom(data) {}

// 00A71CE0
NiObject* NiTriStrips::CreateObject()
{
    return new NiTriStrips;
}

NiTriStrips* NiTriStrips::IsTriStrips() const
{
    return const_cast<NiTriStrips*>(this);
}

// 00A71DB0
NiObject* NiTriStrips::MakeClone(CloningProcess& process)
{
    auto* clone = new NiTriStrips;
    NiTriBasedGeom::CopyMemberData(clone, &process);
    return clone;
}

// 00A71E00: retain the vertex base across virtual GetTriangleIndices (slot 43).
void NiTriStrips::GetTrianglePoints(unsigned short triangle, NiPoint3** a, NiPoint3** b, NiPoint3** c)
{
    auto* data = static_cast<NiTriStripsData*>(m_spModelData.m_pObject);
    NiPoint3* vertices = data->m_pkVertex;
    unsigned short i, j, k;
    data->GetTriangleIndices(triangle, &i, &j, &k);
    *a = &vertices[i];
    *b = &vertices[j];
    *c = &vertices[k];
}

''')
        return _INCLUDES + '#include "NiTriStripsData.h"\n' + block(
            text, '// Calls FUN_00a80610, then if the renderer', 'void __cdecl FUN_00a80400();', '''
// 00A71D30
void NiTriStrips::RenderImmediate(NiRenderer* renderer)
{
    NiGeometry::RenderImmediate(renderer);
    if ((renderer->m_eFrameState == 1 || renderer->m_eFrameState == 2) &&
        renderer->m_bRenderTargetGroupActive == 1)
        ((void(__thiscall*)(NiRenderer*, NiTriStrips*))(*(void***)renderer)[108])(renderer, this);
}

// 00A71D70
void NiTriStrips::RenderWithRenderer(NiRenderer* renderer)
{
    NiGeometry::RenderImmediate(renderer);
    if ((renderer->m_eFrameState == 1 || renderer->m_eFrameState == 2) &&
        renderer->m_bRenderTargetGroupActive == 1)
        ((void(__thiscall*)(NiRenderer*, NiTriStrips*))(*(void***)renderer)[110])(renderer, this);
}

''')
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
        text = edit(text, 'void __cdecl NiScreenGeometry_CreateObject();',
                    'NiObject* __cdecl NiScreenGeometry_CreateObject();')
        text = edit(text, 'FUN_00a64900("NiScreenGeometry", NiScreenGeometry_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenGeometry", NiScreenGeometry_CreateObject);')
        text = edit(text, 'void __cdecl CreateNiTriStrips();\n', '')
        text = '#include "NiTriStrips.h"\n' + edit(
            text, 'FUN_00a64900("NiTriStrips", CreateNiTriStrips);',
            'NiStream::RegisterObjectLoader("NiTriStrips", NiTriStrips::CreateObject);')
        text = edit(text, 'void __cdecl NiScreenElements_CreateObject();',
                    'NiObject* __cdecl NiScreenElements_CreateObject();')
        text = edit(text, 'void __cdecl CreateNiTriShapeX();\n', '')
        text = edit(text, 'FUN_00a64900("NiScreenElements", NiScreenElements_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenElements", NiScreenElements_CreateObject);')
        return '#include "NiTriShape.h"\n' + edit(
            text, 'FUN_00a64900("NiTriShape", CreateNiTriShapeX);',
            'NiStream::RegisterObjectLoader("NiTriShape", NiTriShape::CreateObject);')
    return text
