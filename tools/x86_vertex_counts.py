"""Win32 NiGeometryData slot 36: stored count vs. active dynamic vertices."""
from x86_doors import block, edit
from x86_scene_lock import NI

GEOMETRY = NI + 'nigeometrydata.cpp'
STRIPS = NI + 'nitristripsdynamicdata.cpp'
SHAPE = 'src/bsshader/distantlodshaderproperty.cpp'
PARTICLES = 'include/NiParticlesData.h'


def vertex_counts(text, path):
    if path == GEOMETRY:
        # The four explicit base-qualified reads (004A8AE0) also use +8.
        return block(text, 'struct GeomView\n', 'void __cdecl FUN_00ec61c0(', '''#include <cstddef>
static_assert(offsetof(NiGeometryData, m_usVertices) == 0x08);
// @fnv 0x00a669e0
unsigned short NiGeometryData::GetVertexCount()
{
    return m_usVertices;
}

''')
    # PC slots A923A0 and A81710 return a different word than the base.
    # Keep the const, nonvirtual overload visible for direct callers.
    if path == PARTICLES:
        name, field, offset = 'NiParticlesData', 'm_usActive', 0x50
    elif path == STRIPS:
        name, field, offset = 'FUN_00a92340', 'm_usActiveVertices', 0x50
    elif path == SHAPE:
        name, field, offset = 'NiDynamicTriShapeData', 'unk58', 0x58
    else:
        return text
    anchor = '    unsigned short ' + field + ';'
    prefix = 'struct FUN_00a92340 : NiTriStripsData\n{\n' if path == STRIPS else ''
    text = edit(text, prefix + anchor, prefix + f'''    using NiGeometryData::GetVertexCount;
    unsigned short GetVertexCount() override {{ return {field}; }}
{anchor}''')
    return text + f'\n#include <cstddef>\nstatic_assert(offsetof({name}, {field}) == {offset:#x});\n'
