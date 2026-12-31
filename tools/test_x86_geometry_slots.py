"""Exercise Win32 geometry query dispatch separately from the scene and renderer."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_geometry_slots import GEOMETRY, PARTICLE
from x86_dynamic_triangles import LIST_HEADER, STRIP_HEADER, SHAPE_ACTIVE, STRIP_ACTIVE


def run():
    data = source(GEOMETRY)
    particle = source(PARTICLE + 'nipsysdata_o2_variant.cpp')
    assert SHAPE_ACTIVE in source(LIST_HEADER)
    assert STRIP_ACTIVE in source(STRIP_HEADER)
    check('geometry_slots', '\n'.join([
        method(data, 'class SlotOverride') + ';',
        r'''
#include <cassert>
struct Buffer : SlotOverride {
    int last = -1;
    bool enabled = false;
    bool HasSlot(int i) override { last = i; return enabled; }
};
void SlotOverride::v00() {}
bool SlotOverride::HasSlot(int) { assert(false); return false; }
struct NiTriShapeData;
struct NiTriStripsData;
struct NiGeometryData {
    unsigned short m_usDataFlags = 0, m_usVertices = 5;
    void *m_pkBuffData = nullptr, *m_pkNormal = nullptr, *m_pkTexture = nullptr;
    void *m_pkVertex = nullptr, *m_pkColor = nullptr;
    virtual void SetActiveVertexCount(unsigned short);
    virtual unsigned short GetVertexCount() { return m_usVertices; }
    virtual NiTriStripsData* AsTriStripsData();
    virtual NiTriShapeData* AsTriShapeData();
    virtual bool ContainsVertexData(int);
};
struct NiParticlesData : NiGeometryData {
    unsigned short m_usActive = 0;
    void SetActiveVertexCount(unsigned short) override;
};
struct Triangle : NiGeometryData {
    virtual void SetActiveTriangleCount(unsigned short) = 0;
    virtual unsigned short GetNumTriangles() = 0;
    virtual void GetStripData(unsigned short*, const unsigned short**, const unsigned short**, unsigned*) = 0;
};
struct Shape : Triangle {
    unsigned short m_usActiveVertices = 0, m_usActiveTriangles = 0;
    unsigned short* m_pusTriList = nullptr;
''', SHAPE_ACTIVE, r'''
};
struct Strip : Triangle {
    unsigned short m_usActiveVertices = 0, m_usActiveTriangles = 0, m_usStrips = 0;
    unsigned short *m_pusStripLengths = nullptr, *m_pusStripLists = nullptr;
''', STRIP_ACTIVE, r'''
};
''',
        data[data.index('void NiGeometryData::SetActiveVertexCount('):data.index('struct FUN_00a67660_obj')],
        method(particle, 'void __fastcall SetActiveParticleCount('),
        method(particle, 'void NiParticlesData::SetActiveVertexCount('),
        r'''
#include <initializer_list>
int main() {
    NiGeometryData d;
    d.SetActiveVertexCount(9);
    assert(d.GetVertexCount() == 5 && !d.AsTriShapeData() && !d.AsTriStripsData());
    Buffer b;
    d.m_pkBuffData = &b;
    for (int i = -1; i <= 15; ++i) {
        assert(!d.ContainsVertexData(i) && b.last == i);
        b.enabled = true;
        assert(d.ContainsVertexData(i));
        b.enabled = false;
    }
    d.m_pkVertex = d.m_pkNormal = d.m_pkColor = d.m_pkTexture = &d;
    for (int flags : {0, 1, 2, 15, 0x0fff, 0x8000, 0xffff}) {
        d.m_usDataFlags = flags;
        for (int i = -1; i <= 15; ++i) {
            bool expected = i == 0 || i == 3 || i == 4 || (i == 5 && (flags & 1)) ||
                            ((i == 13 || i == 14) && (flags & 0xf000));
            assert(d.ContainsVertexData(i) == expected && b.last == i);
        }
    }
    d.m_pkBuffData = nullptr;
    d.m_pkNormal = nullptr;
    assert(!d.ContainsVertexData(13) && !d.ContainsVertexData(14));
    NiParticlesData p;
    p.SetActiveVertexCount(3);
    assert(p.m_usActive == 3);
    p.SetActiveVertexCount(7);
    assert(p.m_usActive == 5);
    Shape shape;
    Strip strip;
    unsigned short count, input[] = {0,1,2}, size = 9;
    const unsigned short *lengths, *indices;
    unsigned total;
    shape.m_pusTriList = strip.m_pusStripLists = input;
    strip.SetActiveTriangleCount(0);
    strip.m_usStrips = 1;
    strip.m_pusStripLengths = &size;
    for (Triangle* t : {static_cast<Triangle*>(&shape), static_cast<Triangle*>(&strip)}) {
        t->SetActiveVertexCount(7);
        t->SetActiveTriangleCount(4);
        assert(t->GetVertexCount() == 7 && t->GetNumTriangles() == 4 && t->m_usVertices == 5);
        t->GetStripData(&count, &lengths, &indices, &total);
        assert(indices == input);
        if (t == &shape) assert(count == 4 && !lengths && total == 12);
        else assert(count == 1 && lengths == &size && size == 4 && total == 6);
    }
}
''']))


if __name__ == '__main__':
    run()
