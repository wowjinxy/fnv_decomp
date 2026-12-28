"""Exercise the Win32 pair-map and filter through each real secondary base."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import bodies, check
from x86_pair_map import PAIR


def fixture():
    text = source(PAIR)
    assert '#include "fnv_win32_pair_filter.inl"' in text
    assert 'struct Derived' not in text and 'DEF4D0Primary' not in text
    support = ROOT / 'tools/x64'
    memory = (support / 'fnv_native_havok_memory.cpp').read_text()
    filters = (support / 'fnv_native_world_filters.inl').read_text()
    return r'''
#include <cassert>
#include <new>
#include <cstring>
#include <algorithm>
#include <stdexcept>
#include "fnv_win32_pair_filter.inl"
static thread_local hkMemoryRouter* threadRouter;
''' + memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator'):memory.index('// PC 0x00C908C0')] + memory[
        memory.index('void hkMemoryAllocator::blockAllocBatch'):memory.index('// 0x00C85730/50/60')
    ] + filters[:filters.index('struct hkBoolRet')] + bodies() + r'''
int sequence;
void hkReferencedObject::addReference() const {
    assert(sequence==0 && m_referenceCount==1);
    ++m_referenceCount;
}
void hkReferencedObject::removeReference() const {
    assert(sequence++==0 && m_referenceCount==2);
    --m_referenceCount;
}
void hkReferencedObject::operator delete(void*) { assert(false); }
const hkClass* hkReferencedObject::getClassType() const { assert(false); return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*, const hkClass*) const { assert(false); }

struct Recorder : hkMemoryAllocator {
    CB1BC0Pair entries[8];
    void* expected;
    void* blockAlloc(int n) override { assert(n==128 && sequence==0); return entries; }
    void blockFree(void* p, int size) override {
        if (!p) { assert(size==0 && sequence==0); return; }
        if (p==entries) {
            assert(sequence++==1 && size==128);
            for (auto& entry:entries) assert(entry.key==CB1BC0Key(-1));
        } else assert(sequence++==2 && p==expected && size==0x8123);
    }
    void getMemoryStatistics(MemoryStatistics&) override { assert(false); }
    int getAllocatedSize(const void*, int) override { assert(false); return 0; }
};

hkpCollidableBoundingVolumeData::hkpCollidableBoundingVolumeData() {}
hkpCollidable::hkpCollidable(const void*,const void*,int type) throw()
    : m_ownerOffset(-16),m_broadPhaseHandle(type) {}
struct Child : hkpCollisionFilter {
    bool accept=false;
    hkBool IsCollisionEnabled(const hkpCollidable&, const hkpCollidable&) const override { return accept; }
    hkBool IsCollisionEnabled(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                             const hkpShapeContainer&, hkpShapeKey) const override { return accept; }
    hkBool IsCollisionEnabled(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                             const hkpShapeContainer&, const hkpShapeContainer&,
                             hkpShapeKey, hkpShapeKey) const override { return accept; }
    int FilterAabb(const CollisionAgentContext&, const hkpCdBody&, const hkpCdBody&,
                   const hkpBvTreeShape*, hkAabb&, hkpShapeKey*, int) const override { assert(false); return 0; }
    hkBool IsCollisionEnabled(const WorldRayCastInput&, const hkpCollidable&) const override { return accept; }
    hkBoolRet IsCollisionEnabled(const ShapeRayCastQuery&, const hkpShapeCollection&,
                                const hkpShapeContainer&, hkpShapeKey) const override { return accept; }
};
template<class Base> __declspec(noinline) void dispose(Base* filter) { delete filter; }
'''


def run():
    check('pair_filter', fixture() + r'''
struct Body {
    unsigned char prefix[16];
    hkpCollidable body{static_cast<const void*>(nullptr),nullptr,1};
};
int main() {
    Recorder heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    Child child;
    Body first{}, second{};
    auto a=reinterpret_cast<hkpEntity*>(&first);
    auto b=reinterpret_cast<hkpEntity*>(&second);
    assert(PairKey(reinterpret_cast<hkpEntity*>(0x80000010u),reinterpret_cast<hkpEntity*>(0x30))==
           0x0000002f80000010ULL);

    for (int i=0;i<6;++i) {
        alignas(16) unsigned char data[0x40];
        sequence=0;
        heap.expected=data;
        auto p=::new (data) hkpPairCollisionFilter(&child);
        p->m_memSizeAndFlags=0x8123;
        assert(child.getReferenceCount()==2 && p->m_type==5 && p->getReferenceCount()==1);
        child.accept=false;
        assert(!p->IsCollisionEnabled(first.body,second.body));
        child.accept=true;
        assert(p->IsCollisionEnabled(first.body,second.body));
        assert(p->disableCollisionsBetween(a,b)==1 && p->disableCollisionsBetween(b,a)==2);
        assert(!p->IsCollisionEnabled(first.body,second.body));
        assert(p->pairEnabled(nullptr,b) && !p->pairEnabled(b,a));
        first.body.m_broadPhaseHandle.m_type=2;
        assert(p->IsCollisionEnabled(first.body,second.body));
        first.body.m_broadPhaseHandle.m_type=1;
        assert(p->enableCollisionsBetween(a,b)==1 && !p->pairEnabled(b,a));
        assert(p->enableCollisionsBetween(b,a)==0 && p->pairEnabled(b,a));
        assert(p->enableCollisionsBetween(b,a)==0);
        assert(p->disableCollisionsBetween(a,b)==1);
        switch(i) {
        case 0: dispose<hkReferencedObject>(p); break;
        case 1: dispose<hkpCollidableCollidableFilter>(p); break;
        case 2: dispose<hkpShapeCollectionFilter>(p); break;
        case 3: dispose<hkpRayShapeCollectionFilter>(p); break;
        case 4: dispose<hkpRayCollidableFilter>(p); break;
        default: p->~hkpPairCollisionFilter();
        }
        assert(child.getReferenceCount()==1 && sequence==(i==5 ? 2 : 3));
    }
}
''')


if __name__ == '__main__':
    run()
