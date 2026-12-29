"""Win32 point collector: real lifecycle, both hit paths and PC pivot sort."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_collector_owners import OWNER
from x86_all_contacts import CAMERA, CONTACT, COMPARE, SORT, HEADER
from x86_contact_refs import SPLAT
from x86_hit_caster import ALLOC, HIT


def run():
    base, camera, contact, compare, sort = map(source, (OWNER, CAMERA, CONTACT, COMPARE, SORT))
    code = r'''
#include <cassert>
#include <cstring>
#include <new>
#include <cmath>
#include "hkpAllCdPointCollector.h"
#include "fnv_win32_contact_sort.h"

alignas(16) RootContact289 spill[16]{};
int allocated, released, deleted;
void* expected;
struct hkMemoryAllocator {
    void* bufAlloc(int& bytes) {
        assert(!allocated && bytes==sizeof(spill)); ++allocated; return spill;
    }
    void* bufRealloc(void*,int,int&) { assert(false); return nullptr; }
    void bufFree(void* p,int bytes) {
        assert(!released && p==spill && bytes==sizeof(spill)); ++released;
    }
    void blockFree(void* p,int bytes) {
        assert(!deleted && p==expected && bytes==0x3a0 && released); ++deleted;
    }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    hkMemoryAllocator& heap() { static hkMemoryAllocator heap; return heap; }
};
struct hkArrayUtil {
    static void _reserve(hkMemoryAllocator&,void*,int,int);
    static void _reserveMore(hkMemoryAllocator&,void*,int);
};
struct ByteArray { enum { DONT_DEALLOCATE_FLAG=0x80000000u, CAPACITY_MASK=0x3fffffff }; };
'''
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    code += memory[memory.index('struct ArrayHeader {'):memory.index('using ByteArray =')]
    for prefix in ('void hkArrayUtil::_reserve(', 'void hkArrayUtil::_reserveMore('):
        code += method(memory, prefix) + '\n'
    for prefix in ('void hkpCdPointCollector::reset(', 'hkpCdPointCollector::hkpCdPointCollector(',
                   'hkpCdPointCollector::~hkpCdPointCollector('):
        code += definition(base, prefix) + '\n'
    for prefix in ('void hkpAllCdPointCollector::operator delete(', 'void hkpAllCdPointCollector::reset(',
                   'void* hkpAllCdPointCollector::FUN_00621140('):
        code += method(camera, prefix) + '\n'
    code += camera[camera.index('static_assert(sizeof(RootContact289)'):]
    code += contact[contact.index('static RootContact289& NextContact'):]
    for prefix in ('static float ContactDistance(', 'static bool ContactLess(', 'int Predicate369::CompareBool('):
        code += method(compare, prefix) + '\n'
    code += sort[sort.index('// @fnv 0x009b2ed0'):]
    splat = source(SPLAT)
    hit, alloc = source(HIT), source(ALLOC)
    code += r'''
#include "fnv_win32_decal_caster.h"
struct ScreenSplatter { static FUN_00622c80* Activate(float, bool); };
const float runtimeFloatSettingDefault38 = 256.0f;
static int groups, created;
unsigned bhkCollisionFilter_GetNewSystemGroup() { return 4 + groups++; }
#include "fnv_win32_hit_caster.h"
namespace FnvGame {
    struct TestSetting { float value; float* Float() { return &value; } };
    TestSetting Float58{12}, Float59{24};
}
alignas(16) unsigned char casters[4][0x3d0];
static int freed;
struct MemoryManager {
    static MemoryManager& Instance() { static MemoryManager mm; return mm; }
    void* Allocate(unsigned n) {
        assert(n==0x3b0+16 && created<4);
        int i=created++;
        return casters[i]+i;
    }
    void Deallocate(void* p) {
        assert(freed<4);
        int i=freed++ ^ 1;
        assert(p==casters[i]+i);
    }
};
'''
    for prefix in ('char* __cdecl ourMemalign(unsigned char acAlignment, unsigned int aSize)\n',
                   'void* __cdecl Object_OurMemalign_Thunk(', 'void __cdecl ourMemalignFree('):
        code += method(alloc, prefix) + '\n'
    code += method(splat, 'void* FUN_00622c80::operator new(') + '\n'
    code += hit[hit.index('static HitCaster* smallHitCaster'):hit.index('// @fnv 0x00626f10')]
    start = splat.index('FUN_00622c80* DAT_011cc200 = nullptr;')
    code += splat[start:splat.index('\n', splat.index('DAT_011cc1fc = nullptr;', start))]
    code += r'''
static int refs, alignedFrees;
void NiRefObject::IncRefCount() { ++refs; }
void NiRefObject::DecRefCount() { assert(refs>0); --refs; }
void CallWithParam(int param) {
    void* p=reinterpret_cast<void*>(param);
    assert(released==1 && refs==(alignedFrees==3 ? 1 : 0));
    if (!alignedFrees) assert(p==expected); // placement test below
    else {
        assert((reinterpret_cast<unsigned>(p)&15)==0);
        if (alignedFrees==1) assert(DAT_011cc200==p && DAT_011cc1fc);
        else if (alignedFrees==2) assert(DAT_011cc1fc==p && !DAT_011cc200);
        else if (alignedFrees==3) assert(largeHitCaster==p && smallHitCaster);
        else assert(alignedFrees==4 && smallHitCaster==p && !largeHitCaster);
        ourMemalignFree(p);
    }
    ++alignedFrees;
}
void HitCaster::HitCaster_Init(float radius, unsigned id) {
    assert(!phantom.value && !collector.m_hits.count);
    assert((radius==12 && id==6) || (radius==24 && id==7));
    phantom.Set(reinterpret_cast<NiRefObject*>(casters[id-4]));
}
void FUN_00622c80::DecalCaster_Init(float width,unsigned group) {
    assert(!m_kSplatters.value && !collector.m_hits.count);
    assert((width==1 && group==3) || (width==32 && group==4) || (width==256 && group==5));
}
'''
    for prefix in ('void FUN_00622c80::operator delete(', 'void* FUN_00622c80::Destroy(',
                   'FUN_00622c80::FUN_00622c80(', 'float DecalCaster_GetMaxDecalWidthSmall()\n',
                   'float DecalCaster_GetMaxDecalWidthLarge()\n', 'FUN_00622c80* ScreenSplatter::Activate(',
                   'void DecalCaster_ClearInstance()\n'):
        code += method(splat, prefix) + '\n'
    for prefix in ('void* HitCaster::operator new(', 'void HitCaster::operator delete(',
                   'HitCaster::HitCaster(', 'HitCaster::~HitCaster(', 'HitCaster* HitCaster::Destroy(',
                   'HitCaster* HitCaster_GetInstance(', 'void Runtime_ReleaseStorage_00626f10()\n'):
        code += method(hit, prefix) + '\n'
    check('all_contacts', code + r'''
struct ContactPointPair : S_00cab970_Src {};
int main() {
    {
        hkpAllCdPointCollector c;
        c.sortHits();
        assert(c.m_hits.data==c.m_hits.local && c.m_hits.capacity==0x80000008 && !c.m_hits.count);
        ContactPointPair pair{};
        S_00cab970_Cd root{0,33,0,nullptr}, middle{0,44,0,&root}, leaf{0,55,0,&middle};
        pair.bodyA=&leaf; pair.bodyB=&root;
        pair.a.x=2; pair.b.w=-5;
        static_cast<hkpCdPointCollector&>(c).AddCdPoint(pair);
        auto& hit=c.m_hits.data[0];
        assert(c.m_hits.count==1 && hit.position.x==2 && hit.normal.w==-5);
        assert(hit.rootA==&root && hit.shapeKeyA==55 && hit.rootB==&root && hit.shapeKeyB==33);
        assert(hit.pathA[0]==44 && hit.pathA[1]==55 && hit.pathA[2]==~0u && hit.pathB[0]==~0u);
    }
    assert(!released && !allocated && !deleted);
    alignas(16) unsigned char storage[0x3a0];
    auto* c=::new(storage) hkpAllCdPointCollector;
    expected=c;
    for(int i=8;i>=0;--i) {
        RootContact289 root{};
        root.normal.w=float(i-2); root.position.w=float(100-i);
        root.pathA[7]=i; root.pathB[7]=2*i;
        c->AddCdPoint(&root);
        if(i) assert(!allocated);
    }
    assert(allocated==1 && c->m_hits.count==9 && c->m_hits.data==spill);
    c->sortHits();
    for (int i=0;i<9;++i) {
        assert(spill[i].normal.w==i-2 && spill[i].position.w==100-i);
        assert(spill[i].pathA[7]==i && spill[i].pathB[7]==2*i);
    }
    spill[0].normal.w=NAN;
    Predicate369 less{};
    assert(!less.CompareBool(spill[0],spill[1]) && !less.CompareBool(spill[1],spill[0]));
    c->m_earlyOutDistance=-1;
    static_cast<hkpCdPointCollector*>(c)->reset();
    unsigned bits;
    std::memcpy(&bits,&c->m_earlyOutDistance,4);
    assert(bits==0x7f7fffee && !c->m_hits.count && c->m_hits.data==spill && !released);
    assert(c->FUN_00621140(3)==expected && released==1 && deleted==1);
    alignas(16) unsigned char decal[0x3b0];
    expected=decal;
    auto* d=::new(decal) FUN_00622c80(1,3);
    auto* token=reinterpret_cast<NiRefObject*>(storage);
    d->m_kSplatters.Set(token);
    d->m_kSplatters.Set(token);
    assert(refs==1);
    d->m_kSplatters.Set(nullptr);
    assert(!refs);
    d->m_kSplatters.Set(token);
    assert(d->Destroy(1)==expected && !refs && alignedFrees==1 && deleted==1);
    auto get = ScreenSplatter::Activate;
    assert(!get(32,false) && !get(33,false) && !created && !groups);
    auto* small=get(32,true);
    assert(small && small==DAT_011cc1fc && !DAT_011cc200 && get(NAN,true)==small);
    auto* large=get(32.001f,true);
    assert(large && large==DAT_011cc200 && large!=small);
    assert(get(1,false)==small && get(256,false)==large && get(33,true)==large);
    assert(created==2 && groups==2);
    DecalCaster_ClearInstance();
    assert(!get(32,false) && !get(33,false) && alignedFrees==3);
    DecalCaster_ClearInstance();
    assert(alignedFrees==3 && freed==2 && deleted==1);
    auto pick=HitCaster_GetInstance;
    assert(!pick(0,false) && !pick(1,false) && !pick(-1,true) && !pick(2,true));
    auto* a=pick(0,true);
    assert(a && a==smallHitCaster && !largeHitCaster && refs==1);
    auto* b=pick(1,true);
    assert(b && b!=a && b==largeHitCaster && refs==2);
    assert(pick(0,true)==a && pick(1,false)==b && groups==4 && created==4);
    Runtime_ReleaseStorage_00626f10();
    assert(!refs && !pick(0,false) && !pick(1,false) && freed==4);
    Runtime_ReleaseStorage_00626f10();
    assert(alignedFrees==5 && freed==4 && deleted==1);
}
''', [HEADER])


if __name__ == '__main__':
    run()
