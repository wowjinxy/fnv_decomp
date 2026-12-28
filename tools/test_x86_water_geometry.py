"""Win32 auto-water scene handles and the shared geometry data accessors."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_scene_defaults import STENCIL_CTOR, VERTEX_COUNT, WATER


def run():
    water = source(WATER)
    assert water.count('->Model()') == 4 and water.count('->Geometry()') == 5
    assert water.count('->SetName(') == water.count('->NiAVObject_AttachProperty(') == 2
    check('water_geometry', '\n'.join([
        LAYOUT,
        definition(water, 'struct NodeObj') + ';',
        definition(source(VERTEX_COUNT), 'unsigned short NiGeometry::GetVertexCount()'),
        definition(source(STENCIL_CTOR), 'NiPoint3* NiGeometry::GetVertices()'),
        TEST,
    ]))


LAYOUT = r'''
#include <cassert>
#include <cstring>
#include <new>
struct NiPoint3 { float x,y,z; };
struct NiGeometryData {
    unsigned table, count;
    unsigned short m_usVertices, id;
    unsigned rest[5];
    NiPoint3* m_pkVertex;
};
struct NiAVObject { unsigned words[46]; };
struct NiGeometry : NiAVObject {
    struct { NiGeometryData* m_pObject; } m_spModelData;
    unsigned short GetVertexCount();
    NiPoint3* GetVertices();
};
'''


TEST = r'''
int main() {
    static_assert(offsetof(NiGeometryData, m_usVertices) == 8);
    static_assert(offsetof(NiGeometryData, m_pkVertex) == 0x20);
    static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
    NiAVObject model{};
    NiGeometry mesh{};
    NiGeometryData data{};
    NiPoint3 points[2]{};
    alignas(NodeObj) unsigned char storage[sizeof(NodeObj)];
    // Only observe the owner's borrowed fields; its destructor is not linked yet.
    auto* node = ::new(storage) NodeObj{};
    assert(!node->Model() && !node->Geometry());
    node->model = &model;
    node->geometry = &mesh;
    mesh.m_spModelData.m_pObject = &data;
    data.count = 42;
    data.id = 0x1234;
    assert(!node->Geometry()->GetVertexCount() && !mesh.GetVertices());
    data.m_usVertices = 0xffff;
    data.m_pkVertex = points;
    unsigned char before[sizeof(storage)];
    memcpy(before, storage, sizeof(storage));
    assert(node->Model() == &model && node->Geometry() == &mesh);
    assert(node->Geometry()->GetVertexCount() == 65535);
    assert(node->Geometry()->GetVertices() == points);
    assert(data.count == 42 && data.id == 0x1234 && !memcmp(before, storage, sizeof(storage)));
    NiGeometryData next{};
    next.m_usVertices = 1;
    next.m_pkVertex = points+1;
    mesh.m_spModelData.m_pObject = &next;
    assert(mesh.GetVertexCount() == 1 && mesh.GetVertices() == points+1);
}
'''


if __name__ == '__main__':
    run()
