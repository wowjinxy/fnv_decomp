"""Win32 strip loaders and geometry: test the production data and object methods."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_state import NI


def run():
    strips = source(NI + 'nitristrips.cpp')
    data = source(NI + 'nitristripsdata_o2_variant.cpp')
    assert source(NI + 'nimainsdm.cpp').count(
        'NiStream::RegisterObjectLoader("NiTriStrips", NiTriStrips::CreateObject);') == 1
    check('strip_objects', '\n'.join([r'''
#include <cassert>
struct NiPoint3 { float x, y, z; };
struct NiTriStripsData {
    NiPoint3* m_pkVertex;
    unsigned short *m_pusStripLengths, *m_pusStripLists;
    virtual void GetTriangleIndices(unsigned short, unsigned short*, unsigned short*, unsigned short*);
};
struct CloningProcess { int copies=0; };
struct NiObject { virtual ~NiObject()=default; };
struct NiRenderer {
    void* slots;
    int m_eFrameState;
    unsigned char m_bRenderTargetGroupActive;
};
static int pre, rendered;
struct NiGeometry : NiObject {
    void RenderImmediate(NiRenderer*) {++pre;}
};
struct NiTriBasedGeom : NiGeometry {
    struct {NiTriStripsData* m_pObject;} m_spModelData;
    NiTriBasedGeom(NiTriStripsData* d=nullptr):m_spModelData{d} {}
    void CopyMemberData(NiTriBasedGeom* dest, CloningProcess* p) {
        assert(!dest->m_spModelData.m_pObject);
        dest->m_spModelData=m_spModelData;
        ++p->copies;
    }
};
struct NiTriStrips : NiTriBasedGeom {
    NiTriStrips() throw()=default;
    NiTriStrips(NiTriStripsData*);
    NiTriStrips* IsTriStrips() const;
    void GetTrianglePoints(unsigned short, NiPoint3**, NiPoint3**, NiPoint3**);
    static NiObject* CreateObject();
    NiObject* MakeClone(CloningProcess&);
    void RenderImmediate(NiRenderer*);
    void RenderWithRenderer(NiRenderer*);
};
static NiTriStrips* expected;
static void __fastcall drawA(NiRenderer*,void*,NiTriStrips* p) {assert(p==expected);rendered=108;}
static void __fastcall drawB(NiRenderer*,void*,NiTriStrips* p) {assert(p==expected);rendered=110;}
''',
        method(data, 'void __fastcall GetTriangleStripIndices('),
        method(data, 'void NiTriStripsData::GetTriangleIndices('),
        strips[strips.index('NiTriStrips::NiTriStrips(NiTriStripsData*'):strips.index('// 00A71CE0')],
        *(method(strips, sig) for sig in (
            'NiObject* NiTriStrips::CreateObject(', 'NiObject* NiTriStrips::MakeClone(',
            'NiTriStrips* NiTriStrips::IsTriStrips(', 'void NiTriStrips::GetTrianglePoints(',
            'void NiTriStrips::RenderImmediate(', 'void NiTriStrips::RenderWithRenderer(')),
        r'''
int main() {
    NiPoint3 vertices[8]{};
    unsigned short lengths[]={5,3}, lists[]={0,1,2,3,4,5,6,7};
    NiTriStripsData d;
    d.m_pkVertex=vertices;
    d.m_pusStripLengths=lengths;
    d.m_pusStripLists=lists;
    NiTriStrips obj(&d);
    assert(obj.IsTriStrips()==&obj);
    CloningProcess process;
    auto* loaded=static_cast<NiTriStrips*>(NiTriStrips::CreateObject());
    assert(!loaded->m_spModelData.m_pObject);
    auto* clone=static_cast<NiTriStrips*>(obj.MakeClone(process));
    assert(clone!=&obj && process.copies==1 && clone->m_spModelData.m_pObject==&d);
    int order[][3]={{0,1,2},{2,1,3},{2,3,4},{5,6,7}};
    for(int i=0;i<4;++i) {
        NiPoint3 *a,*b,*c;
        clone->GetTrianglePoints(i,&a,&b,&c);
        assert(a==vertices+order[i][0] && b==vertices+order[i][1] && c==vertices+order[i][2]);
    }
    void* table[111]{};
    table[108]=reinterpret_cast<void*>(&drawA);
    table[110]=reinterpret_cast<void*>(&drawB);
    expected=clone;
    for(int state=0;state<4;++state) for(unsigned char active=0;active<3;++active) {
        NiRenderer renderer{table,state,active};
        bool draw=(state==1 || state==2) && active==1;
        pre=rendered=0;
        clone->RenderImmediate(&renderer);
        assert(pre==1 && rendered==(draw?108:0));
        rendered=0;
        clone->RenderWithRenderer(&renderer);
        assert(pre==2 && rendered==(draw?110:0));
    }
    delete loaded;
    delete clone;
}
''']))


if __name__ == '__main__':
    run()
