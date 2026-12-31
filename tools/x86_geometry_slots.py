"""Win32 geometry data dispatch for the screen quad, static meshes and particles."""
from x86_doors import block, edit
from x86_screen_geometry import MAIN, GEOMETRY
from x86_particle_pools import PARTICLE


def geometry_slots(text, path):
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
