"""Old screen series: empty slots, equality prefix and binary payload."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_pool import SCREEN


def run():
    data = source(SCREEN)
    check('legacy_screen_stream', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <new>
#include <vector>
struct NiObject {};
struct NiStream {
    unsigned v=0x0a00010f;
    unsigned pos=0;
    unsigned parent=0;
    std::vector<unsigned char> bytes;
};
void SaveRaw(NiStream& s, void* p, unsigned n) {
    auto* b=static_cast<unsigned char*>(p);
    s.bytes.insert(s.bytes.end(),b,b+n);
}
NiStream* Input91950(NiStream& s) {return &s;}
unsigned Version91950(NiStream& s) {return s.v;}
template<class T> void Read91950(NiStream* s,T* p,unsigned n) {
    unsigned total=n*sizeof(T);
    assert(s->pos+total<=s->bytes.size());
    memcpy(p,s->bytes.data()+s->pos,total);
    s->pos+=total;
}
template<class T> void Load91950(NiStream& s,T& x) {Read91950(&s,&x,1);}
struct NiPoint2 {
    float x,y;
    bool ForwardCall_0051c330(const NiPoint2& o) const {return x!=o.x || y!=o.y;}
    void SaveBinary(NiStream* s) {SaveRaw(*s,this,8);}
};
struct NiColorA {
    float r=0,g=0,b=0,a=0;
    bool operator!=(const NiColorA& o) const {return memcmp(this,&o,16)!=0;}
    void SaveBinary(NiStream& s) {SaveRaw(s,this,16);}
};
struct Element91950 {
    unsigned short vertices,sets;
    NiPoint2* points;
    NiColorA* colors;
    NiPoint2* textures;
};
struct Pool {
    Element91950 items[4]{};
    unsigned n=0;
    Element91950* Get() {assert(n<4); return items+n++;}
    void Deallocate(void* p) {assert(!p);}
} g_memoryManager, *g_screenElementPool=&g_memoryManager;
namespace FnvMemory {void* Allocate(size_t n) {return malloc(n);}}
void* _NiMalloc_00aa1070(unsigned n) {return malloc(n);}
struct NiGeometryData : NiObject {
    void LoadBinary(NiStream& s) {s.parent=1;}
};
struct NiTriShapeData : NiGeometryData {
    bool pass=true;
    bool IsEqual(NiObject*) const {return pass;}
    void LoadBinary(NiStream& s) {s.parent=2;}
    void SaveBinary(NiStream& s) {s.parent=3;}
};
struct NiScreenGeometryData : NiTriShapeData {
    bool m_bPixelAccurate=false;
    unsigned short m_usVertices=0, m_usTriangles=0;
    unsigned m_uiTriListLength=0;
    unsigned short* m_pusTriList=nullptr;
    struct Entries {
        unsigned short m_usSize=0,m_usESize=0;
        Element91950* m_pBase[5]{};
        void SetSize(unsigned n) {assert(n<=5);}
        void SetAt(unsigned i,Element91950* p) {
            assert(i<5 && p);
            m_usSize=i+1; ++m_usESize; m_pBase[i]=p;
        }
    } m_kEntries;
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
};
''',
        method(data, 'void NiScreenGeometryData::LoadBinary('),
        method(data, 'void NiScreenGeometryData::SaveBinary('),
        method(data, 'bool NiScreenGeometryData::IsEqual('),
        r'''
int main() {
    NiPoint2 points[]={{2,3},{4,5}}, textures[]={{1,2},{3,4},{5,6},{7,8}};
    NiColorA colors[]={{1,0,0,1},{0,1,0,1}};
    Element91950 entry{2,2,points,colors,textures};
    NiScreenGeometryData a,b;
    a.m_bPixelAccurate=true;
    a.m_kEntries.SetAt(0,&entry);
    a.m_kEntries.SetAt(2,&entry);
    NiStream s;
    a.SaveBinary(s);
    assert(s.parent==3 && s.bytes.size()==179 && s.bytes[0]==1 && s.bytes[1]==3);
    b.LoadBinary(s);
    assert(s.parent==2 && s.pos==179 && b.m_kEntries.m_usSize==3 && b.m_kEntries.m_usESize==2);
    assert(!b.m_kEntries.m_pBase[1] && a.IsEqual(&b) && b.IsEqual(&a));
    NiStream out;
    b.SaveBinary(out);
    assert(s.bytes==out.bytes);
    b.m_kEntries.m_pBase[2]->points[1].x=6;
    assert(a.IsEqual(&b)); // the occupied count stops at the gap
    b.m_kEntries.m_pBase[0]->textures[3].y=9;
    assert(!a.IsEqual(&b));
    b.m_kEntries.m_pBase[0]->textures[3].y=8;
    a.pass=false;
    assert(!a.IsEqual(&b));
    NiStream old;
    old.v--;
    old.bytes={0,3,0,1,0,3,0,0,0,1,0,2,0,0,0,0,0};
    NiScreenGeometryData legacy;
    legacy.LoadBinary(old);
    assert(old.parent==1 && old.pos==old.bytes.size() && legacy.m_usVertices==3);
    assert(legacy.m_usTriangles==1 && legacy.m_uiTriListLength==3 && legacy.m_pusTriList[2]==2);
    free(legacy.m_pusTriList);
    for(unsigned i=0;i<2;i++) {
        auto& item=g_memoryManager.items[i];
        delete[] item.points;
        delete[] item.textures;
        free(item.colors);
    }
}
''']))


if __name__ == '__main__':
    run()
