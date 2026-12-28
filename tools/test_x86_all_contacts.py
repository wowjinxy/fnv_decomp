"""Win32 point collector: real lifecycle, both hit paths and PC pivot sort."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_collector_owners import OWNER
from x86_all_contacts import CAMERA, CONTACT, COMPARE, SORT, HEADER
from x86_contact_refs import SPLAT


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
    code += r'''
#include "fnv_win32_decal_caster.h"
static int refs, alignedFrees;
void NiRefObject::IncRefCount() { ++refs; }
void NiRefObject::DecRefCount() { assert(refs>0); --refs; }
void CallWithParam(int param) {
    assert(reinterpret_cast<void*>(param)==expected && !refs && released==1);
    ++alignedFrees;
}
void FUN_00622c80::DecalCaster_Init(float width,unsigned group) {
    assert(width==1 && group==3 && !m_kSplatters.value && !collector.m_hits.count);
}
'''
    for prefix in ('void FUN_00622c80::operator delete(', 'void* FUN_00622c80::Destroy(',
                   'FUN_00622c80::FUN_00622c80('):
        code += method(splat, prefix) + '\n'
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
}
''', [HEADER])


if __name__ == '__main__':
    run()
