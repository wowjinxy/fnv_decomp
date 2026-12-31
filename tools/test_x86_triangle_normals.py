"""Win32 list/strip winding, shared normals, NBT clearing and active counts."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_triangle_normals import MAIN, GEOMETRY, NORMALS, STRIP_NORMALS, UNITIZE, POINTS


def run():
    geom, shape, strip = map(source, (GEOMETRY, NORMALS, STRIP_NORMALS))
    check('triangle_normals', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cmath>
#include <new>
#include "NiPoint3.h"
#include "NiPoint3Sqrt.h"
unsigned* NiPoint3_ms_pSqrtTable;
void* _NiMalloc_00aa1070(unsigned bytes) { return std::malloc(bytes); }
struct Memory {
    size_t allocated;
    void* Allocate(size_t n) { allocated=n; return std::malloc(n); }
} g_memoryManager;
using U = unsigned short;
struct Additional { bool IsPacked() {return false;} };
struct NiGeometryData {
    struct { Additional* m_pObject=nullptr; } m_spAdditionalGeomData;
    U m_usVertices=0, m_usDataFlags=0, m_usDirtyFlags=0;
    NiPoint3 *m_pkNormal=nullptr, *m_pkVertex=nullptr;
    virtual U GetVertexCount() {return m_usVertices;}
    virtual void RecalculateNormals()=0;
    void EnsureNormals(bool);
    void SetDirtyFlags(unsigned);
};
struct Shared { U m_usNormalCount; U* m_pusNormalIndices; };
struct NiTriShapeData : NiGeometryData {
    U m_usTriangles=0, m_usSharedNormalsArraySize=0;
    U* m_pusTriList=nullptr;
    Shared* m_pkSharedNormals=nullptr;
    virtual U GetNumTriangles() {return m_usTriangles;}
    void RecalculateNormals() override;
};
struct ActiveShape : NiTriShapeData {
    U GetNumTriangles() override {return 1;}
    U GetVertexCount() override {return 4;}
};
struct NiTriStripsData : NiGeometryData {
    U m_usStrips=0;
    U *m_pusStripLists=nullptr, *m_pusStripLengths=nullptr;
    void RecalculateNormals() override;
};
''',
        method(source(MAIN+'nipoint3.cpp'), 'unsigned int* __cdecl BuildSqrtLut()'),
        method(source(POINTS), 'void NiPoint3::NormalizePoints('),
        method(source(UNITIZE), 'void NiPoint3::NiPoint3_UnitizeVector('),
        method(shape, 'inline NiPoint3::NiPoint3('),
        method(shape, 'inline NiPoint3 NiPoint3::operator-('),
        method(source('src/speedtree/branch_ob1_variant.cpp'), 'NiPoint3 NiPoint3::Cross('),
        method(geom, 'struct NormalVec') + ';',
        method(geom, 'void NiGeometryData::EnsureNormals('),
        method(geom, 'void NiGeometryData::SetDirtyFlags('),
        method(shape, 'void NiTriShapeData::RecalculateNormals('),
        method(strip, 'void NiTriStripsData::RecalculateNormals('),
        r'''
int main() {
    NiPoint3_ms_pSqrtTable = BuildSqrtLut();
    struct Record { NiPoint3 p; unsigned guard; };
    Record points[5];
    for (unsigned i=0; i<5; ++i) {
        points[i].p=NiPoint3(0,0,i ? -4.f : 0.f);
        points[i].guard=77;
    }
    NiPoint3::NormalizePoints(&points[0].p,5,sizeof(Record));
    for (unsigned i=0; i<5; ++i)
        assert(points[i].p.z==(i ? -1.f : 0.f) && points[i].guard==77);
    NiPoint3 verts[]={{0,0,0},{2,0,0},{0,2,0},{2,2,0},{0,0,0}};
    U list[]={0,1,2,0,2,1}, duplicate=3;
    Shared shared[5]{};
    shared[0]={1,&duplicate};
    ActiveShape shape;
    shape.m_usVertices=5;
    shape.m_usTriangles=2;
    shape.m_usDataFlags=0x1000;
    shape.m_pkVertex=verts;
    shape.m_pusTriList=list;
    shape.m_pkSharedNormals=shared;
    shape.m_usSharedNormalsArraySize=5;
    NiGeometryData* data=&shape;
    data->RecalculateNormals();
    assert(data->m_usDirtyFlags==2 && g_memoryManager.allocated==15*sizeof(NiPoint3));
    for (int i=0; i<15; ++i)
        assert(data->m_pkNormal[i].z==(i<4 ? 1.f : 0.f));
    auto* buffer=data->m_pkNormal;
    shape.m_usSharedNormalsArraySize=4;
    buffer[14].z=9;
    data->RecalculateNormals();
    assert(data->m_pkNormal==buffer && buffer[3].z==0 && buffer[14].z==0);
    std::free(buffer);
    U lengths[]={4,3}, indices[]={0,1,2,3,0,0,4};
    NiTriStripsData strip;
    strip.m_usVertices=5;
    strip.m_pkVertex=verts;
    strip.m_usStrips=2;
    strip.m_pusStripLengths=lengths;
    strip.m_pusStripLists=indices;
    data=&strip;
    data->RecalculateNormals();
    assert(data->m_usDirtyFlags==2 && g_memoryManager.allocated==5*sizeof(NiPoint3));
    for (int i=0; i<5; ++i)
        assert(data->m_pkNormal[i].z==(i<4 ? 1.f : 0.f));
    std::free(data->m_pkNormal);
    std::free(NiPoint3_ms_pSqrtTable);
}
''']), ('include/NiPoint3.h','include/NiPoint3Sqrt.h'))


if __name__ == '__main__':
    run()
