"""Win32 auto-water scene handles and the shared geometry data accessors."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_face_geometry import DECAL, FACE, MODEL
from x86_scene_defaults import BIPED, MODEL_LOADER, MODEL_READS, STENCIL_CTOR, VERTEX_COUNT, WATER


def run():
    water = source(WATER)
    assert water.count('->Model()') == 4 and water.count('->Geometry()') == 5
    assert water.count('->SetName(') == water.count('->NiAVObject_AttachProperty(') == 2
    for path, count in MODEL_READS.items():
        text = source(path)
        assert '->NiGeometry_GetModelData()' not in text and text.count('->GetModelData()') >= count
    controller = source('src/gamebryo2.2/corelibs/nimain/nitimecontroller.h')
    face, decal = source(FACE), source(DECAL)
    assert face.count('extra->GetModel()') == 3
    assert face.count('extra->GetModel()->GetSkinInstance()') == 2
    assert face.count('reinterpret_cast<NiTriBasedGeom*>(aNode5)->GetSkinInstance()') == 5
    assert decal.count('->GetSkinInstance()') >= 3
    assert '->NiGeometry_GetSkinInstance()' not in face + decal
    assignment = source('src/gamebryo2.2/corelibs/nianimation/nibonelodcontroller.cpp')
    check('water_geometry', '\n'.join([
        LAYOUT,
        definition(water, 'struct NodeObj') + ';',
        definition(source(VERTEX_COUNT), 'unsigned short NiGeometry::GetVertexCount()'),
        definition(source(STENCIL_CTOR), 'NiPoint3* NiGeometry::GetVertices()'),
        definition(source(MODEL_LOADER), 'NiSkinInstance* NiGeometry::GetSkinInstance()'),
        definition(source(MODEL), 'NiSkinInstance* BSFaceGenModel::GetSkinInstance()'),
        definition(assignment, 'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* p)'),
        definition(source(BIPED), 'void NiGeometry::SetSkinInstance('),
        definition(controller, 'inline NiGeometryData* NiGeometry::GetModelData() {'),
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
struct NiSkinInstance;
static NiSkinInstance** slot;
static unsigned events;
struct NiRefObject {
    unsigned refs;
    void DecRefCount();
    void IncRefCount();
};
struct NiSkinInstance : NiRefObject {};
void NiRefObject::DecRefCount() { assert(*slot == this && refs); --refs; events = 10*events + 1; }
void NiRefObject::IncRefCount() { assert(*slot == this); ++refs; events = 10*events + 2; }
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer& operator=(T*);
};
struct NiGeometry : NiAVObject {
    struct { NiGeometryData* m_pObject; } m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    NiSkinInstance* GetSkinInstance();
    void SetSkinInstance(NiSkinInstance*);
    NiGeometryData* GetModelData();
    unsigned short GetVertexCount();
    NiPoint3* GetVertices();
};
struct NiTriBasedGeom : NiGeometry {};
struct FaceGenGeometryModel {
    unsigned padding[4];
    NiPointer<NiTriBasedGeom> m_pRenderedNodeEntry;
};
struct BSFaceGenModel {
    unsigned padding[2];
    FaceGenGeometryModel* pMeshData;
    NiSkinInstance* GetSkinInstance();
};
'''


TEST = r'''
int main() {
    BSFaceGenModel face{};
    FaceGenGeometryModel input{};
    NiTriBasedGeom tri{};
    NiSkinInstance held{};
    held.refs = 42;
    assert(!face.GetSkinInstance());
    face.pMeshData = &input;
    assert(!face.GetSkinInstance());
    input.m_pRenderedNodeEntry.m_pObject = &tri;
    assert(!face.GetSkinInstance());
    tri.m_spSkinInstance.m_pObject = &held;
    assert(face.GetSkinInstance() == &held && held.refs == 42);
    input.m_pRenderedNodeEntry.m_pObject = nullptr;
    assert(!face.GetSkinInstance() && held.refs == 42);
    static_assert(offsetof(NiGeometryData, m_usVertices) == 8);
    static_assert(offsetof(NiGeometryData, m_pkVertex) == 0x20);
    static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
    static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc);
    NiAVObject model{};
    NiGeometry mesh{};
    assert(!mesh.GetSkinInstance() && !mesh.GetModelData());
    NiSkinInstance skin{{73}}, other{{6}};
    slot = &mesh.m_spSkinInstance.m_pObject;
    mesh.SetSkinInstance(nullptr);
    assert(!events);
    mesh.SetSkinInstance(&skin);
    mesh.SetSkinInstance(&skin);
    assert(events == 2 && skin.refs == 74);
    NiGeometryData data{};
    NiPoint3 points[2]{};
    alignas(NodeObj) unsigned char storage[sizeof(NodeObj)];
    // Only observe the owner's borrowed fields; its destructor is not linked yet.
    auto* node = ::new(storage) NodeObj{};
    assert(!node->Model() && !node->Geometry());
    node->model = &model;
    node->geometry = &mesh;
    mesh.m_spModelData.m_pObject = &data;
    assert(mesh.GetModelData() == &data && mesh.GetSkinInstance() == &skin);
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
    assert(mesh.GetModelData() == &next && mesh.GetSkinInstance() == &skin);
    mesh.SetSkinInstance(&other);
    assert(events == 212 && skin.refs == 73 && other.refs == 7 && mesh.GetSkinInstance() == &other);
    mesh.SetSkinInstance(nullptr);
    mesh.SetSkinInstance(nullptr);
    assert(events == 2121 && other.refs == 6);
    assert(!mesh.GetSkinInstance() && skin.refs == 73 && mesh.GetModelData() == &next);
    assert(mesh.GetVertexCount() == 1 && mesh.GetVertices() == points+1);
}
'''


if __name__ == '__main__':
    run()
