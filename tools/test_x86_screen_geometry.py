"""Win32 startup screen: real rectangle, UV, dirty-bit and bounding-sphere code."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_geometry import BOUND, GEOMETRY, MAIN, SCREEN, STARTUP


def run():
    main, bounds, geo, data = map(source, (STARTUP, BOUND, GEOMETRY, SCREEN))
    assert all(main.count('::FnvScreen::' + name + '(') == 1
               for name in ('SetRectangle', 'SetTextures', 'UpdateBound'))
    check('screen_geometry', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstddef>
#include "NiBound.h"
NiBound::NiBound() = default;
const NiPoint3 NiPoint3::ZERO{};
struct NiPoint2 { float x, y; };
struct Extra { bool IsPacked() const { return true; } };
''', method(source(MAIN + 'niscreenelementsdata_decls.h'), 'class NiScreenElementsData__Polygon') + ';',
        r'''
struct NiGeometryData {
    struct { Extra* m_pObject = nullptr; } m_spAdditionalGeomData;
    unsigned short m_usVertices = 0, m_usDataFlags = 1, m_usDirtyFlags = 0x3000;
    NiPoint3* m_pkVertex;
    NiPoint2* m_pkTexture;
    NiPoint3* GetVertices();
    NiPoint2* NiGeometryData_GetTextureSet(unsigned short);
    void SetDirtyFlags(unsigned);
};
struct NiScreenElementsData : NiGeometryData {
    NiBound m_kBound;
    bool m_bBoundNeedsUpdate = false;
    unsigned short m_usMaxPQuantity = 3;
    unsigned short* m_ausPIndexer;
    NiScreenElementsData__Polygon* m_akPolygon;
    bool SetRectangle(int, float, float, float, float);
    bool SetRectangleBounds(int, unsigned short, float, float, float, float);
    void NiScreenElementsData_UpdateBound();
};
struct NiGeometry {
    NiGeometryData* data;
    NiGeometryData* GetModelData() { return data; }
};
''',
        method(bounds, 'void NiBound::ComputeFromPoints('),
        method(bounds, 'void NiBound::ComputeBoundingSphere('),
        method(geo, 'void NiGeometryData::SetDirtyFlags('),
        method(data, 'inline NiPoint3* NiGeometryData::GetVertices('),
        method(data, 'NiPoint2* NiGeometryData::NiGeometryData_GetTextureSet('),
        method(data, 'bool NiScreenElementsData::SetRectangle('),
        method(data, 'bool NiScreenElementsData::SetRectangleBounds('),
        method(data, 'void NiScreenElementsData::NiScreenElementsData_UpdateBound('),
        method(main, 'bool SetRectangle(NiGeometry*'),
        method(main, 'bool SetTextures(NiGeometry*'),
        method(main, 'void UpdateBound(NiGeometry*'),
        r'''
int main() {
    NiScreenElementsData d;
    NiGeometry screen{&d};
    NiPoint3 v[6];
    NiPoint2 t[6]{};
    for (auto& p : v) { p.x = 7; p.y = 8; p.z = 0; }
    unsigned short indices[] = {1, 0xffff, 0};
    NiScreenElementsData__Polygon polygons[] = {{3,0,1,0}, {4,1,2,3}};
    d.m_pkVertex = v;
    d.m_akPolygon = polygons;
    d.m_ausPIndexer = indices;
    d.m_pkTexture = nullptr;
    assert(!SetTextures(&screen, 0, 0, 1, 1, 2, 2));
    d.m_pkTexture = t;
    assert(d.NiGeometryData_GetTextureSet(23) == t);
    for (int i = -1; i <= 3; ++i) {
        if (!i) continue;
        assert(!SetRectangle(&screen, i, 2, 3, 6, 8));
        assert(!SetTextures(&screen, i, 0, 2, 3, 6, 8));
    }
    assert(!SetTextures(&screen, 0, 1, 1, 2, 3, 4));
    assert(!d.m_bBoundNeedsUpdate && d.m_usDirtyFlags == 0x3000);
    assert(SetRectangle(&screen, 0, 2, 3, 6, 8));
    assert(d.m_bBoundNeedsUpdate && d.m_usDirtyFlags == 0x3001);
    d.m_usVertices = 5;
    UpdateBound(&screen);
    auto& b = d.m_kBound;
    assert(!d.m_bBoundNeedsUpdate && b.m_kCenter.x == 5 && b.m_kCenter.y == 7);
    assert(b.m_kCenter.z == 0 && b.m_fRadius == 5);
    assert(SetTextures(&screen, 0, 0, 2, 3, 6, 8));
    assert(d.m_usDirtyFlags == 0x3009 && !d.m_bBoundNeedsUpdate);
    for (int i = 1; i <= 4; ++i) {
        assert(v[i].x == (i < 3 ? 2 : 8) && t[i].x == (i < 3 ? 2 : 6));
        bool bottom = i == 2 || i == 3;
        assert(v[i].y == (bottom ? 11 : 3) && t[i].y == (bottom ? 8 : 3));
    }
    assert(v[0].x == 7 && v[5].x == 7 && !t[0].x && !t[5].x);
    Extra packed;
    d.m_spAdditionalGeomData.m_pObject = &packed;
    d.m_usDirtyFlags = 0;
    assert(SetRectangle(&screen, 0, 0, 0, 1, 1) && !d.m_usDirtyFlags);
    d.m_usVertices = 0;
    UpdateBound(&screen);
    assert(!d.m_bBoundNeedsUpdate && b.m_fRadius == 5);
    b.ComputeFromPoints(-1, static_cast<const NiPoint3*>(nullptr));
    assert(!b.m_fRadius && !b.m_kCenter.x && !b.m_kCenter.y && !b.m_kCenter.z);
    b.ComputeBoundingSphere(1, v);
    assert(!b.m_fRadius && b.m_kCenter.x == 7 && b.m_kCenter.y == 8);
    b.ComputeBoundingSphere(4, v+1);
    assert(b.m_kCenter.x == 0.5f && b.m_kCenter.y == 0.5f && b.m_fRadius == sqrtf(0.5f));
    // The radius is the maximum distance to an actual vertex, not a box corner.
    v[1].y = 3; v[2].y = -3; v[3].x = -1; v[1].z = 4; v[2].z = -4;
    b.ComputeFromPoints(4, v+1);
    assert(!b.m_kCenter.x && !b.m_kCenter.y && !b.m_kCenter.z && b.m_fRadius == 5);
}
''']))


if __name__ == '__main__':
    run()
