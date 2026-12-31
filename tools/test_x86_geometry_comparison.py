"""Win32 mesh equality and viewer chains using the generated comparison methods."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_geometry import GEOMETRY
from x86_triangle_data import BASE, SHAPE, STRIPS


def run():
    geom, base, shape, strip = map(source, (GEOMETRY, BASE, SHAPE, STRIPS))
    check('geometry_comparison', '\n'.join([r'''
#include <cassert>
#include <cstring>
using U = unsigned short;
struct NiViewerStringsArray {
    const char* names[32];
    int count;
};
struct Text { const char* m_pcName; };
namespace FnvParticleTypes { const Text geometryData{"geometry"}; }
void AppendViewerString(NiViewerStringsArray& a, const char* s) { a.names[a.count++] = s; }
char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return const_cast<char*>(s); }
#define FORMATTER(id, type) char* NiGetViewerString_##id(const char* s, type) { return const_cast<char*>(s); }
FORMATTER(00a7d410, unsigned char)
FORMATTER(00a7d490, U)
FORMATTER(00a7d4d0, int)
FORMATTER(00a7d510, unsigned)
FORMATTER(00a7d5a0, void*)
struct NiPoint3 { float x,y,z; };
struct NiPoint2 { float x,y; bool ForwardCall_0051c330(NiPoint2 p) {return x!=p.x || y!=p.y;} };
struct NiColorA { int value; bool operator!=(NiColorA b) const {return value!=b.value;} };
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fBoundRadius;
    char* GetViewerString_00a7fb20(const char* p) {return const_cast<char*>(p);}
};
struct NiObject {
    int id;
    virtual bool IsEqual(NiObject* p) const { return p && p->id==id; }
    virtual void GetViewerStrings(NiViewerStringsArray* s) { AppendViewerString(*s, "object"); }
};
#define DISPATCH bool IsEqual(NiObject*) const override; void GetViewerStrings(NiViewerStringsArray*) override;
struct NiGeometryData : NiObject {
    enum { TEXTURE_SET_MASK=1, NBT_METHOD_MASK=0xf000, NBT_METHOD_NONE=0 };
    U m_usVertices, m_usDataFlags, m_usDirtyFlags;
    unsigned char m_ucKeepFlags, m_ucCompressFlags;
    NiBound m_kBound;
    NiPoint3 *m_pkVertex, *m_pkNormal;
    NiPoint2 *m_pkTexture;
    NiColorA *m_pkColor;
    struct { NiObject* m_pObject; } m_spAdditionalGeomData;
    DISPATCH
};
struct NiTriBasedGeomData : NiGeometryData {
    static constexpr Text ms_kRTTI{"triangle"};
    U m_usTriangles;
    DISPATCH
};
struct NiTriShapeData : NiTriBasedGeomData {
    static constexpr Text ms_kRTTI{"shape"};
    unsigned m_uiTriListLength;
    U* m_pusTriList;
    DISPATCH
};
struct NiTriStripsData : NiTriBasedGeomData {
    static constexpr Text ms_kRTTI{"strip"};
    U m_usStrips;
    U *m_pusStripLengths, *m_pusStripLists;
    DISPATCH
};
''',
        geom[geom.index('struct Point3Equality :'):geom.index('// 00A67840:')],
        *(method(s, sig) for s, name in [(geom, 'NiGeometryData'), (base, 'NiTriBasedGeomData'),
                                          (shape, 'NiTriShapeData'), (strip, 'NiTriStripsData')]
          for sig in (f'bool {name}::IsEqual(', f'void {name}::GetViewerStrings(')),
        r'''
int main() {
    NiTriShapeData a{}, b{};
    NiObject* item = &a;
    assert(!item->IsEqual(nullptr) && item->IsEqual(&b));
    NiColorA color{1};
    b.m_pkColor = &color;
    // PC checks the right texture pointer instead of the right color pointer here.
    assert(item->IsEqual(&b) && !b.IsEqual(&a));
    b.m_pkColor = nullptr;
    NiPoint3 normals[3]{}, others[3]{};
    a.m_usVertices=b.m_usVertices=1;
    a.m_pkNormal=normals; b.m_pkNormal=others;
    normals[2].x=1;
    assert(item->IsEqual(&b));
    a.m_usDataFlags=b.m_usDataFlags=0x1000;
    assert(!item->IsEqual(&b));
    normals[2].x=0;
    NiObject x{}, y{};
    a.m_spAdditionalGeomData.m_pObject=&x;
    assert(!item->IsEqual(&b));
    b.m_spAdditionalGeomData.m_pObject=&y;
    assert(item->IsEqual(&b));
    y.id=1;
    assert(!item->IsEqual(&b));
    y.id=0;
    U first[]{0,1,2}, second[]{0,1,2};
    a.m_usTriangles=1;
    assert(!item->IsEqual(&b));
    b.m_usTriangles=1;
    a.m_uiTriListLength=b.m_uiTriListLength=3;
    a.m_pusTriList=first; b.m_pusTriList=second;
    assert(item->IsEqual(&b));
    second[2]=0x102;
    assert(!item->IsEqual(&b));
    NiTriStripsData c{}, d{};
    U length=3, otherLength=3;
    c.m_usStrips=d.m_usStrips=c.m_usTriangles=d.m_usTriangles=1;
    c.m_pusStripLengths=&length; d.m_pusStripLengths=&otherLength;
    c.m_pusStripLists=first; d.m_pusStripLists=second;
    assert(!c.IsEqual(&d));
    second[2]=2;
    assert(c.IsEqual(&d));
    otherLength=1;
    assert(!c.IsEqual(&d));
    NiViewerStringsArray lines{};
    item->GetViewerStrings(&lines);
    assert(lines.count==19 && !strcmp(lines.names[13],"object"));
    assert(!strcmp(lines.names[14],"triangle") && !strcmp(lines.names[18],"m_pusTriList"));
    lines.count=0;
    c.GetViewerStrings(&lines);
    assert(lines.count==20 && !strcmp(lines.names[13],"m_spAdditionalGeomData"));
    assert(!strcmp(lines.names[16],"strip") && !strcmp(lines.names[19],"m_pusStripLists"));
}
''']))


if __name__ == '__main__':
    run()
