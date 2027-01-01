"""Win32 stream loaders and virtual triangle reads in a minimal geometry fixture."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_triangle_data import BASE, MAIN, SHAPE, STRIPS


def run():
    base, shape, strips = map(source, (BASE, SHAPE, STRIPS))
    registry = source(MAIN + 'nimainsdm.cpp')
    for name in ('NiTriShapeData', 'NiTriStripsData'):
        assert f'NiStream::RegisterObjectLoader("{name}", {name}_CreateObject);' in registry
    check('triangle_loaders', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <new>
struct NiObject {
    static void* operator new(size_t size) {
        void* p = ::operator new(size);
        return std::memset(p, 0xcd, size);
    }
    static void operator delete(void* p) { ::operator delete(p); }
    virtual ~NiObject() = default;
};
using U = unsigned short;
struct NiTriBasedGeomData : NiObject {
    U m_usTriangles;
    NiTriBasedGeomData();
    virtual U GetNumTriangles();
    virtual void GetTriangleIndices(U, U*, U*, U*);
    virtual void GetStripData(U*, const U**, const U**, unsigned*);
};
struct NiTriBasedGeom {
    NiObject* model;
    NiObject* GetModelData() { return model; }
    U GetActiveTriangleCount();
};
struct ActiveData : NiTriBasedGeomData {
    U active;
    U GetNumTriangles() override { return active; }
};
struct NiTriShapeData : NiTriBasedGeomData {
    unsigned m_uiTriListLength;
    U* m_pusTriList;
    void* m_pkSharedNormals;
    U m_usSharedNormalsArraySize;
    void* m_pkSNAMemoryBlocks;
    NiTriShapeData();
    void GetTriangleIndices(U, U*, U*, U*) override;
    void GetStripData(U*, const U**, const U**, unsigned*) override;
};
struct NiTriStripsData : NiTriBasedGeomData {
    U m_usStrips;
    U *m_pusStripLengths, *m_pusStripLists;
    NiTriStripsData();
    void GetTriangleIndices(U, U*, U*, U*) override;
    void GetStripData(U*, const U**, const U**, unsigned*) override;
    void GetTriangleStripData(U&, const U*&, const U*&, unsigned&);
};
''',
        base[base.index('NiTriBasedGeomData::NiTriBasedGeomData()'):base.index('struct FakeBinaryStream')],
        method(source('src/fallout_shared/bgsdecalmanager.cpp'),
               'unsigned short NiTriBasedGeom::GetActiveTriangleCount('),
        method(shape, 'void __fastcall NiTriShapeData_GetTriangleIndices('),
        method(strips, 'void __fastcall GetTriangleStripIndices('),
        method(source(MAIN + 'nitristripsdata_o2_nood_variant.cpp'),
               'void NiTriStripsData::GetTriangleStripData('),
        *(unit[unit.index(f'{name}::{name}()'):].split('{}', 1)[0] + '{}'
          for unit, name in [(shape, 'NiTriShapeData'), (strips, 'NiTriStripsData')]),
        *(method(unit, sig) for unit, name in [(shape, 'NiTriShapeData'), (strips, 'NiTriStripsData')]
          for sig in [f'NiObject* __cdecl {name}_CreateObject()',
                      f'void {name}::GetTriangleIndices(', f'void {name}::GetStripData(']),
        r'''
__declspec(noinline) void triangle(NiTriBasedGeomData* data, U i, U a, U b, U c) {
    U x, y, z;
    data->GetTriangleIndices(i, &x, &y, &z);
    assert(x == a && y == b && z == c);
}
int main() {
    ActiveData active;
    active.m_usTriangles = 3;
    NiTriBasedGeom geometry{&active};
    active.active = 1000;
    assert(!(geometry.GetActiveTriangleCount() > 1000));
    active.active = 1001;
    assert(geometry.GetActiveTriangleCount() > 1000);
    active.active = 65535;
    assert(geometry.GetActiveTriangleCount() * 3 == 196605);
    NiObject* (*loaders[])() = {NiTriShapeData_CreateObject, NiTriStripsData_CreateObject};
    auto list = static_cast<NiTriShapeData*>(loaders[0]());
    auto strip = static_cast<NiTriStripsData*>(loaders[1]());
    assert(!list->GetNumTriangles() && !list->m_uiTriListLength && !list->m_pusTriList);
    assert(!list->m_pkSharedNormals && !list->m_usSharedNormalsArraySize && !list->m_pkSNAMemoryBlocks);
    assert(!strip->GetNumTriangles() && !strip->m_usStrips && !strip->m_pusStripLengths && !strip->m_pusStripLists);
    U data[] = {1,2,3,4,5,6,7}, sizes[] = {4,3}, count;
    const U *lengths = sizes, *indices;
    unsigned total;
    list->m_pusTriList = data;
    list->m_usTriangles = 2;
    triangle(list, 1, 4,5,6);
    list->GetStripData(&count, &lengths, &indices, &total);
    assert(count == 2 && !lengths && indices == data && total == 6);
    strip->m_usTriangles = 3;
    strip->m_usStrips = 2;
    strip->m_pusStripLengths = sizes;
    strip->m_pusStripLists = data;
    triangle(strip, 0, 1,2,3);
    triangle(strip, 1, 3,2,4);
    triangle(strip, 2, 5,6,7);
    strip->GetStripData(&count, &lengths, &indices, &total);
    assert(count == 2 && lengths == sizes && indices == data && total == 7);
    strip->m_usTriangles = list->m_usTriangles = 65535;
    strip->GetStripData(&count, &lengths, &indices, &total);
    assert(total == 3);
    list->GetStripData(&count, &lengths, &indices, &total);
    assert(total == 196605);
    delete list;
    delete strip;
}
''']))


if __name__ == '__main__':
    run()
