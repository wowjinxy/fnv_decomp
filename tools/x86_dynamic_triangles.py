"""Win32 dynamic triangle data shared by the scene loaders and distant LOD."""
import re

from x86_doors import block, edit
from x86_vertex_counts import SHAPE, STRIPS, NI

LIST = NI + 'nitrishapedynamicdata.cpp'
LIST_HEADER = 'include/NiTriShapeData.h'
STRIP_HEADER = 'include/NiTriStripsData.h'

# 0109E32C: 00A81810/20, 00A81710/20/30. Active, not allocated, counts.
SHAPE_ACTIVE = '''    void SetActiveVertexCount(unsigned short n) override { m_usActiveVertices = n; }
    unsigned short GetVertexCount() override { return m_usActiveVertices; }
    void SetActiveTriangleCount(unsigned short n) override { m_usActiveTriangles = n; }
    unsigned short GetNumTriangles() override { return m_usActiveTriangles; }
    void GetStripData(unsigned short* count, const unsigned short** lengths,
                      const unsigned short** indices, unsigned* total) override {
        *count = m_usActiveTriangles;
        *lengths = nullptr;
        *indices = m_pusTriList;
        *total = 3u * m_usActiveTriangles;
    }'''

# 0109FC54: 00A92480/90, 00A923A0/B0/C0. 00A92490 also writes strip zero.
STRIP_ACTIVE = '''    void SetActiveVertexCount(unsigned short n) override { m_usActiveVertices = n; }
    unsigned short GetVertexCount() override { return m_usActiveVertices; }
    void SetActiveTriangleCount(unsigned short n) override {
        m_usActiveTriangles = n;
        if (m_usStrips) m_pusStripLengths[0] = n;
    }
    unsigned short GetNumTriangles() override { return m_usActiveTriangles; }
    void GetStripData(unsigned short* count, const unsigned short** lengths,
                      const unsigned short** indices, unsigned* total) override {
        *count = 1;
        *lengths = m_pusStripLengths;
        *indices = m_pusStripLists;
        *total = m_usActiveTriangles + 2u;
    }'''


def declaration(kind, fields, offset, active):
    name = f'NiTri{kind}DynamicData'
    return f'''
#include <cstddef>
class {name} : public NiTri{kind}Data {{
public:
    static const NiRTTI ms_kRTTI;
    {name}();
    {name}(unsigned short, NiPoint3*, NiPoint3*, NiColorA*, NiPoint2*,
        unsigned short, NiGeometryData__DataFlags, unsigned short, {fields}
        unsigned short, unsigned short);
    const NiRTTI* GetRTTI() const override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    using NiGeometryData::GetVertexCount;
{active}
    unsigned short m_usActiveVertices;
    unsigned short m_usActiveTriangles;
}};
static_assert(sizeof({name}) == {offset + 4:#x});
static_assert(offsetof({name}, m_usActiveVertices) == {offset:#x});
static_assert(offsetof({name}, m_usActiveTriangles) == {offset + 2:#x});
'''


def implementation(kind, ctor):
    name, parent = f'NiTri{kind}DynamicData', f'NiTri{kind}Data'
    return f'''
#include "{parent}.h"
#include "NiBinaryStream.h"
#include "NiStream.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"

// 00FB5DC0 / 00FB6230. Parent is a type descriptor, not another string.
const NiRTTI {name}::ms_kRTTI("{name}", &{parent}::ms_kRTTI);
const NiRTTI* {name}::GetRTTI() const {{ return &ms_kRTTI; }}

{name}::{name}() : m_usActiveVertices(0), m_usActiveTriangles(0) {{}}

NiObject* __cdecl {name}_CreateObject()
{{
    return new {name};
}}
{ctor}
bool {name}::IsEqual(NiObject* object) const
{{
    if (!{parent}::IsEqual(object))
        return false;
    auto* other = static_cast<{name}*>(object);
    return m_usActiveVertices == other->m_usActiveVertices &&
           m_usActiveTriangles == other->m_usActiveTriangles;
}}

// Read the raw counts, not through SetActiveTriangleCount: this must not
// change the strip length just read by the parent.
void {name}::LoadBinary(NiStream& stream)
{{
    {parent}::LoadBinary(stream);
    auto read = [&stream](unsigned short& value) {{
        unsigned size = sizeof(value);
        auto* in = stream.m_pkIstr;
        in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &value, sizeof(value), &size, 1);
    }};
    read(m_usActiveVertices);
    read(m_usActiveTriangles);
}}

void {name}::SaveBinary(NiStream& stream)
{{
    {parent}::SaveBinary(stream);
    auto write = [&stream](const unsigned short& value) {{
        unsigned size = sizeof(value);
        auto* out = stream.m_pkOstr;
        out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &value, sizeof(value), &size, 1);
    }};
    write(m_usActiveVertices);
    write(m_usActiveTriangles);
}}

void {name}::GetViewerStrings(NiViewerStringsArray* strings)
{{
    {parent}::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usActiveVertices", m_usActiveVertices));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usActiveTriangles", m_usActiveTriangles));
}}
'''


LIST_CTOR = r'''
// 00A816A0 passes active counts to the base and then restores capacities.
NiTriShapeDynamicData::NiTriShapeDynamicData(
    unsigned short vertices, NiPoint3* positions, NiPoint3* normals, NiColorA* colors,
    NiPoint2* uv, unsigned short sets, NiGeometryData__DataFlags flags,
    unsigned short triangles, unsigned short* indices, unsigned short activeVertices,
    unsigned short activeTriangles)
    : NiTriShapeData(activeVertices, positions, normals, colors, uv, sets, flags, activeTriangles, indices),
      m_usActiveVertices(activeVertices), m_usActiveTriangles(activeTriangles)
{
    m_usVertices = vertices;
    m_usTriangles = triangles;
    m_uiTriListLength = 3u * triangles;
}
'''

STRIP_CTOR = r'''
// 00A92340 forwards the allocated counts and both strip arrays unchanged.
NiTriStripsDynamicData::NiTriStripsDynamicData(
    unsigned short vertices, NiPoint3* positions, NiPoint3* normals, NiColorA* colors,
    NiPoint2* uv, unsigned short sets, NiGeometryData__DataFlags flags,
    unsigned short triangles, unsigned short strips, unsigned short* lengths,
    unsigned short* indices, unsigned short activeVertices, unsigned short activeTriangles)
    : NiTriStripsData(vertices, positions, normals, colors, uv, sets, flags, triangles, strips, lengths, indices),
      m_usActiveVertices(activeVertices), m_usActiveTriangles(activeTriangles) {}
'''


def dynamic_triangles(text, path):
    if path == LIST_HEADER:
        return text + declaration('Shape', 'unsigned short*,', 0x58, SHAPE_ACTIVE)
    if path == STRIP_HEADER:
        return text + declaration('Strips', 'unsigned short, unsigned short*, unsigned short*,', 0x50, STRIP_ACTIVE)
    if path == SHAPE:
        text = block(text, 'struct NiDynamicTriShapeData : NiTriShapeData', 'struct S_Pool\n', '')
        return edit(text, 'new NiDynamicTriShapeData(', 'new NiTriShapeDynamicData(')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        # The loader moves into the same unit as its virtual methods.
        return block(text, 'extern int DAT_0109e32c;', 'struct S_a819e0_O {', '')
    if path not in (LIST, STRIPS):
        return text
    # Both recovered units are entirely dynamic-data methods split across
    # private layouts. Refuse a changed function inventory before replacing.
    expected = ('81730 81800 81820 817c0 81810 81830 818b0 81910 81710 81720 81850'
                if path == LIST else '923c0 92430 92470 92480 923f0 92490 92340 924b0 924d0 92590 92530 923b0')
    if re.findall(r'// @fnv 0x([0-9a-f]+)', text) != ['00a' + x for x in expected.split()]:
        raise ValueError(f'Unexpected dynamic triangle methods in {path}')
    return implementation('Shape', LIST_CTOR) if path == LIST else implementation('Strips', STRIP_CTOR)
