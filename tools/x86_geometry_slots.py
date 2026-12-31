"""Win32 geometry data dispatch for the screen quad, static meshes and particles."""
from x86_doors import block, edit
from x86_screen_geometry import MAIN, GEOMETRY
from x86_particle_pools import PARTICLE


def geometry_slots(text, path):
    text = geometry_storage(text, path)
    if path == 'include/NiGeometryData.h':
        text = edit(text, 'class GeometryBufferView;', '''class GeometryBufferView;
class NiTriStripsData;
class NiTriShapeData;''')
        text = edit(text, 'virtual void vf35();', 'virtual void SetActiveVertexCount(unsigned short);')
        text = edit(text, 'virtual void vf37();', 'virtual NiTriStripsData* AsTriStripsData();')
        return edit(text, 'virtual void vf38();', 'virtual NiTriShapeData* AsTriShapeData();')
    if path == 'include/NiTriBasedGeomData.h':
        return edit(text, 'virtual void vf41();', 'virtual void SetActiveTriangleCount(unsigned short);')
    if path == 'include/NiTriShapeData.h':
        return edit(text, '    NiTriShapeData();',
                    '    NiTriShapeData();\n    NiTriShapeData* AsTriShapeData() override { return this; }')
    if path == 'include/NiTriStripsData.h':
        return edit(text, '    NiTriStripsData();',
                    '    NiTriStripsData();\n    NiTriStripsData* AsTriStripsData() override { return this; }')
    if path == GEOMETRY:
        return block(text, 'class SlotOwner\n', 'struct FUN_00a67660_obj', VERTEX)
    if path == MAIN + 'nitribasedgeomdata.cpp':
        return text + '''
// Static data uses 00A89AF0 (ret 4); dynamic shapes and strips store active counts.
void NiTriBasedGeomData::SetActiveTriangleCount(unsigned short) {}
'''
    if path == 'include/NiParticlesData.h':
        return edit(text, '    virtual void vf41(unsigned short);',
                    '    void SetActiveVertexCount(unsigned short) override;\n    virtual void vf41(unsigned short);')
    if path == 'include/NiParticleMeshesData.h':
        text = edit(text, '    virtual void vf35();\n', '')
        return edit(text, 'void SetActiveVertexCount(unsigned short);',
                    'void SetActiveVertexCount(unsigned short) override;')
    if path == 'include/NiMeshPSysData.h':
        return edit(text, '    virtual void vf35();',
                    '    void SetActiveVertexCount(unsigned short n) override { SetActiveVertexCount_00c308d0(n); }')
    if path == PARTICLE + 'nipsysdata_o2_variant.cpp':
        return text + '''
void NiParticlesData::SetActiveVertexCount(unsigned short active)
{
    SetActiveParticleCount(this, nullptr, active);
}
'''
    if path == 'src/bsshader/distantlodshaderproperty.cpp':
        return edit(text, '    unsigned short GetVertexCount() override { return unk58; }', SHAPE_ACTIVE)
    if path == MAIN + 'nitristripsdynamicdata.cpp':
        return edit(text, '    unsigned short GetVertexCount() override { return m_usActiveVertices; }', STRIP_ACTIVE)
    return text

# 0109E32C: 00A81810/20, 00A81710/20/30. Active, not allocated, counts.
SHAPE_ACTIVE = '''    void SetActiveVertexCount(unsigned short n) override { unk58 = n; }
    unsigned short GetVertexCount() override { return unk58; }
    void SetActiveTriangleCount(unsigned short n) override { unk5a = n; }
    unsigned short GetNumTriangles() override { return unk5a; }
    void GetStripData(unsigned short* count, const unsigned short** lengths,
                      const unsigned short** indices, unsigned* total) override {
        *count = unk5a;
        *lengths = nullptr;
        *indices = m_pusTriList;
        *total = 3u * unk5a;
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

VERTEX = r'''
static_assert(offsetof(NiGeometryData, m_usDataFlags) == 0xc);
static_assert(offsetof(NiGeometryData, m_pkNormal) == 0x24);
static_assert(offsetof(NiGeometryData, m_pkColor) == 0x28);
static_assert(offsetof(NiGeometryData, m_pkBuffData) == 0x34);

// Slots 35, 37 and 38: 00A89AF0 (ret 4) and 00E7CD40 (return null).
void NiGeometryData::SetActiveVertexCount(unsigned short) {}
NiTriStripsData* NiGeometryData::AsTriStripsData() { return nullptr; }
NiTriShapeData* NiGeometryData::AsTriShapeData() { return nullptr; }

// 00A66C00: query the renderer buffer first, even for unknown parameters.
bool NiGeometryData::ContainsVertexData(int parameter)
{
    if (m_pkBuffData && static_cast<SlotOverride*>(m_pkBuffData)->HasSlot(parameter))
        return true;
    switch (parameter) {
    case 0: return m_pkVertex != nullptr;
    case 3: return m_pkNormal != nullptr;
    case 4: return m_pkColor != nullptr;
    case 13: case 14: return m_pkNormal && (m_usDataFlags & 0xf000);
    default:
        // The PC compares the *low bit* to thresholds 1..8, not a four-bit count.
        return parameter >= 5 && parameter <= 12 && m_pkTexture &&
               (m_usDataFlags & 1) >= parameter - 4;
    }
}

'''


def geometry_storage(text, path):
    if path == 'include/NiGeometryData.h':
        return edit(text, '    virtual ~NiGeometryData();', '''    virtual ~NiGeometryData();
    void SetObjectBound(NiBound*) override;
    unsigned GetBlockAllocationSize() override;
    NiObjectGroup* GetGroup() override;
    void SetGroup(NiObjectGroup*) override;''')
    if path == 'include/NiTriStripsData.h':
        return edit(text, '    virtual ~NiTriStripsData();',
                    '    virtual ~NiTriStripsData();\n    unsigned GetBlockAllocationSize() override;')
    if path == GEOMETRY:
        text = block(text, 'struct FUN_00a67020_shell', '// 00A67BF0', '''
// 00A67020 copies out of the geometry, despite the inherited method name.
void NiGeometryData::SetObjectBound(NiBound* out)
{
    if (out) {
        out->m_kCenter = m_kBound.m_kCenter;
        out->m_fRadius = m_kBound.m_fRadius;
    }
}

NiObjectGroup* NiGeometryData::GetGroup()
{
    return NiGeometryData_GetGroup();
}

void NiGeometryData::SetGroup(NiObjectGroup* group)
{
    NiGeometryData_SetGroup(group);
}

''')
        text = block(text, 'struct FUN_00a66f90_cls : public NiGeometryData',
                     '// Computes the total geometry data size', '')
        text = edit(text, 'unsigned int FUN_00a66f90_cls::NiGeometryData_GetBlockAllocationSize()',
                    'unsigned int NiGeometryData::GetBlockAllocationSize()')
        return edit(text, 'return FUN_00e7cd40_base() + total;',
                    'return NiObject::GetBlockAllocationSize() + total;')
    if path != MAIN + 'nitristripsdata_o2_variant.cpp':
        return text
    text = edit(text, 'void _delete(void*, unsigned int);',
                '#include "NiObjectGroup.h"\n#include "fnv_native_allocator.h"')
    text = block(text, 'struct SharedData_S\n', '// @fnv 0x00a760c0', '')
    text = block(text, '    SharedData_S* sharedData =', '    unsigned short total = 0;', '''
    if (self->GetGroup()) {
        if (data1 != self->m_pusStripLengths)
            self->GetGroup()->DecRefCount();
        if (data2 != self->m_pusStripLists)
            self->GetGroup()->DecRefCount();
    } else {
        if (data1 != self->m_pusStripLengths)
            _NiFree_00aa10f0(self->m_pusStripLengths);
        if (data2 != self->m_pusStripLists)
            _NiFree_00aa10f0(self->m_pusStripLists);
    }
''')
    text = block(text, '// The shared geometry header has no allocation-size override;',
                 'class A76340BinaryStream', '''
// 00A76020 wraps the index count before adding the strip-length table.
unsigned NiTriStripsData::GetBlockAllocationSize()
{
    unsigned short indices = m_usTriangles + 2 * m_usStrips;
    return NiGeometryData::GetBlockAllocationSize() + 2u * (indices + m_usStrips);
}

''')
    text = edit(text, 'void* __cdecl _NiMalloc_00aa1070(unsigned int);', '')
    text = block(text, 'struct SharedView\n', '}  // namespace fnv_00a761c0', '')
    text = edit(text, '((SharedView*)GetGroup())->Allocate(', 'GetGroup()->Allocate(', 2)
    return block(text, 'extern "C" void __cdecl operator_delete_sized', '// @fnv 0x00a75ec0', '''
// 00A76040: both tables count as group references, even for an empty strip.
NiTriStripsData::~NiTriStripsData()
{
    if (GetGroup()) {
        GetGroup()->DecRefCount();
        GetGroup()->DecRefCount();
    } else {
        _NiFree_00aa10f0(m_pusStripLengths);
        _NiFree_00aa10f0(m_pusStripLists);
    }
}

''')
