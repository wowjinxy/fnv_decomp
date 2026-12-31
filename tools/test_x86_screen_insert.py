"""Win32 screen polygon insertion with the native allocator and real growth path."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_geometry import MAIN, GEOMETRY, SCREEN, STARTUP


def run():
    main, data = source(STARTUP), source(SCREEN)
    assert main.count('::FnvScreen::Insert(') == 1
    check('screen_insert', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cmath>
#include "fnv_native_allocator.h"
#include "fnv_win32_scene_basis.h"
#include "MemoryManagerGlobals.h"
#include "NiPoint2.h"
#include "NiColorA.h"
''',
        method(source('src/bsshader/imagespaceeffectparam.h'), 'NiColorA::NiColorA(float'),
        method(source(MAIN + 'niscreenelementsdata_decls.h'), 'class NiScreenElementsData__Polygon') + ';',
        method(data, 'inline void* NiPoint2::operator new[]('),
        method(data, 'static inline NiPoint3 NegatePoint(const NiPoint3& p)'),
        r'''
struct Extra { bool IsPacked() const { return true; } };
struct NiObject {};
struct NiGeometryData : NiObject {
    struct { Extra* m_pObject = nullptr; } m_spAdditionalGeomData;
    unsigned short m_usVertices = 0, m_usDataFlags = 0, m_usDirtyFlags = 0x4000;
    NiPoint3 *m_pkVertex = nullptr, *m_pkNormal = nullptr;
    NiPoint2* m_pkTexture = nullptr;
    NiColorA* m_pkColor = nullptr;
    unsigned short m_usTriangles = 0;
    unsigned m_uiTriListLength = 0;
    unsigned short* m_pusTriList = nullptr;
    void SetDirtyFlags(unsigned);
    ~NiGeometryData() {
        if (m_pusTriList) _NiFree_00aa10f0(m_pusTriList);
        delete[] m_pkVertex;
        delete[] m_pkNormal;
        delete[] m_pkTexture;
        delete[] m_pkColor;
    }
};
struct NiScreenElementsData : NiGeometryData {
    NiScreenElementsData__Polygon* m_akPolygon;
    unsigned short* m_ausPIndexer;
    unsigned short m_usMaxPQuantity, m_usPGrowBy, m_usPQuantity;
    unsigned short m_usMaxVQuantity, m_usVGrowBy, m_usMaxIQuantity, m_usIGrowBy;
    bool m_bBoundNeedsUpdate;
    NiScreenElementsData();
    NiScreenElementsData(bool, bool, unsigned short, int, int, int, int, int, int);
    ~NiScreenElementsData();
    int Insert(unsigned short, unsigned short, const unsigned short*);
};
struct NiGeometry {
    NiGeometryData* data;
    NiGeometryData* GetModelData() { return data; }
};
''',
        method(source(GEOMETRY), 'void NiGeometryData::SetDirtyFlags('),
        method(data, 'NiScreenElementsData::NiScreenElementsData()'),
        method(data, 'NiScreenElementsData::NiScreenElementsData(\n'),
        method(data, 'NiScreenElementsData::~NiScreenElementsData()'),
        method(data, 'NiObject* __cdecl NiScreenElementsData_CreateObject()'),
        method(data, 'int NiScreenElementsData::Insert('),
        method(main, 'int Insert(NiGeometry*'),
        r'''
int main() {
    assert(FnvMemory::Initialize());
    auto* blank = static_cast<NiScreenElementsData*>(NiScreenElementsData_CreateObject());
    assert(!blank->m_akPolygon && !blank->m_ausPIndexer && !blank->m_pkVertex);
    assert(!blank->m_usMaxPQuantity && !blank->m_usIGrowBy && !blank->m_bBoundNeedsUpdate);
    delete blank;
    NiScreenElementsData startup(false, false, 1, 1, 1, 4, 1, 2, 1);
    assert(startup.m_usDataFlags == 1 && startup.m_pkTexture && !startup.m_pkNormal && !startup.m_pkColor);
    assert(startup.m_usMaxIQuantity == 6 && startup.m_ausPIndexer[0] == 0xffff);
    assert(startup.Insert(4, 2, nullptr) == -1 && !startup.m_usPQuantity);
    assert(startup.Insert(4, 0, nullptr) == 0 && startup.m_usTriangles == 2);
    NiScreenElementsData small(false, false, 2, -1, -1, 0, 0, 0, -3);
    assert(small.m_usMaxPQuantity == 1 && small.m_usPGrowBy == 1 && small.m_usMaxVQuantity == 1);
    assert(small.m_usIGrowBy == 3 && small.m_usMaxIQuantity == 3 && small.m_usVGrowBy == 1);
    assert(small.m_pkTexture && !small.m_usDataFlags);
    small.m_pkTexture[1].y = 7;
    NiScreenElementsData d(true, true, 1, 1, 2, 4, 2, 2, 1);
    assert(d.m_pkNormal[3].z == -1 && std::signbit(d.m_pkNormal[3].x));
    assert(!d.m_pkColor[2].r && !d.m_pkColor[2].a);
    NiGeometry screen{&d};
    assert(Insert(&screen, 2, 0, nullptr) == -1);
    assert(Insert(&screen, 4, 2, nullptr) == -1);
    assert(!d.m_usPQuantity && d.m_usDirtyFlags == 0x4000);
    assert(Insert(&screen, 4, 0, nullptr) == 0);
    assert(d.m_usDirtyFlags == 0x4001 && d.m_ausPIndexer[0] == 0);
    assert(d.m_usVertices == 4 && d.m_usTriangles == 2 && d.m_uiTriListLength == 6);
    d.m_pkVertex[0].z = 7;
    d.m_pkNormal[2].x = 2;
    d.m_pkTexture[3].y = 3;
    d.m_pkColor[1].a = 0.25f;
    const unsigned short indices[] = {2, 1, 0};
    assert(Insert(&screen, 3, 1, indices) == 1);
    const unsigned short expected[] = {0, 1, 2, 0, 2, 3, 6, 5, 4};
    assert(!memcmp(d.m_pusTriList, expected, sizeof(expected)));
    assert(d.m_usMaxPQuantity == 3 && d.m_usMaxVQuantity == 10 && d.m_usMaxIQuantity == 12);
    assert(d.m_ausPIndexer[1] == 1 && d.m_ausPIndexer[2] == 0xffff);
    assert(d.m_usPQuantity == 2 && d.m_usVertices == 7 && d.m_usTriangles == 3);
    assert(d.m_uiTriListLength == 9 && d.m_akPolygon[1].m_usTriangleIndexOffset == 6);
    assert(d.m_pkVertex[0].z == 7 && d.m_pkNormal[2].x == 2);
    assert(d.m_pkTexture[3].y == 3 && d.m_pkColor[1].a == 0.25f);
    for (int i = 4; i < 10; ++i) {
        assert(d.m_pkNormal[i].z == -1 && std::signbit(d.m_pkNormal[i].x));
        assert(!d.m_pkColor[i].r && !d.m_pkColor[i].a);
    }
}
''']), native_allocator=True, companions=('#include "fnv_native_global_new.cpp"',))


if __name__ == '__main__':
    run()
