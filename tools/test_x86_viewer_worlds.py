"""Exercise both viewers at the listener, display and allocator boundaries."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_shape_display import RADIUS, SHAPE


def run():
    shape, radius = source(SHAPE), source(RADIUS)

    def part(text, start, end):
        i = text.index(start)
        return text[i:text.index(end, i + len(start))]

    code = '\n'.join([
        PREFIX,
        part(shape, 'static void removeShapeWorld(void*, int);', 'struct S_00c6d840_Pair'),
        part(shape, 'struct Adjustor {', '// @fnv 0x00d661d0'),
        part(shape, 'struct FUN_00d655e0_Item', '#include "fnv_win32_shape_viewer.inl"'),
        part(shape, 'struct FUN_00d66160_cls', 'struct D66180PropertyValue'),
        part(shape, 'namespace fnv_00d65750 {', '// Remove a displayed entity'),
        part(shape, 'static_assert(offsetof(fnv_00d65750::Shell,', '// Bridge from the actual listener'),
        part(radius, 'struct FUN_00d68a70_class', '#include "fnv_win32_viewer_worlds.h"'),
        part(radius, 'static void removeRadiusWorld(void*, int);', '// @fnv 0x00d69180'),
        part(radius, 'struct VObj\n', 'FUN_00d691d0_Class* FUN_00d691d0_Class::Destroy'),
        radius[radius.index('static_assert(offsetof(FUN_00d68b20_cls,'):],
        TEST,
    ])
    check('viewer_worlds', code)


PREFIX = r'''
#include <cassert>
#include <cstdlib>
#include "hkMemoryAllocator.h"
static int blocks, buffers;
static void* owned;
struct hkMemoryRouter {
    hkMemoryAllocator* m_heap;
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }
};
#include "fnv_win32_viewer_worlds.h"
using namespace FnvPhysics;
int DAT_01268fe0 = 71;
void* hkpConvexRadiusViewer_m_tag = (void*)95;
void hkArrayUtil::_reserveMore(hkMemoryAllocator&,void*,int) { abort(); }
void hkArrayUtil::_reserve(hkMemoryAllocator&,void*,int,int) { abort(); }
hkMemoryAllocator::~hkMemoryAllocator() {}
void* hkMemoryAllocator::bufAlloc(int&) { abort(); }
void hkMemoryAllocator::bufFree(void*,int) { abort(); }
void* hkMemoryAllocator::bufRealloc(void*,int,int&) { abort(); }
void hkMemoryAllocator::blockAllocBatch(void**,int,int) { abort(); }
void hkMemoryAllocator::blockFreeBatch(void**,int,int) { abort(); }
bool hkMemoryAllocator::canAllocSingleBlock(int) { abort(); }
bool hkMemoryAllocator::canAllocTotal(int) { abort(); }
void hkMemoryAllocator::resetPeakMemoryStatistics() { abort(); }
struct Heap : hkMemoryAllocator {
    void* blockAlloc(int n) override { assert(n==16); ++blocks; return malloc(n); }
    void blockFree(void* p,int n) override {
        assert(n==16 && blocks>0);
        --blocks;
        free(p);
    }
    void bufFree(void* p,int n) override {
        assert(p==owned && n==12);
        ++buffers;
        owned=nullptr;
    }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
hkMemoryRouter& hkMemoryRouter::getInstance() {
    static Heap heap;
    static hkMemoryRouter router{&heap};
    return router;
}
static ViewerWorlds* viewer;
static int events, actor, drawn;
static int values[]{101,102};
static void* keys[]{values,values+1,nullptr};
static ViewerRecord* deferred;
static bool clearSlot;
static hkpWorld* current;
void FnvWorld::addEntityListener(hkpWorld* w, void* p) {
    assert(events==0 && p==(char*)viewer+0x28);
    current=w; ++events;
}
void FnvPhysics::attach(hkpWorld* w,hkpWorldPostSimulationListener* p) {
    assert(events==1 && w==current && (char*)p==(char*)viewer+0x2c); events=0;
}
void FnvWorld::removeEntityListener(hkpWorld* w,void* p) {
    assert(events==0 && p==(char*)viewer+0x28);
    current=w; ++events;
}
void FnvPhysics::detach(hkpWorld* w,hkpWorldPostSimulationListener* p) {
    assert(events==1 && w==current && (char*)p==(char*)viewer+0x2c); ++events;
}
void hkpEntityListener::EntityAddedCallback(hkpEntity* ent) {
    assert((char*)this==(char*)viewer+0x28 && !events);
    assert(viewer->records[viewer->records.getSize()-1]->world==current);
    assert(int(ent)==++actor);
}
void hkpEntityListener::EntityRemovedCallback(hkpEntity*) { abort(); }
void hkpEntityListener::EntityShapeSetCallback(hkpEntity*) { abort(); }
void hkpEntityListener::entitySetMotionTypeCallback(hkpEntity*) { abort(); }
void hkpEntityListener::EntityDeletionCallback(hkpEntity*) { abort(); }
'''

TEST = r'''
void fnv_00d65750::Listener::v0() { abort(); }
void fnv_00d65750::Listener::v1() { abort(); }
void fnv_00d65750::Listener::v2() { abort(); }
void fnv_00d65750::Listener::v3() { abort(); }
void fnv_00d65750::Listener::v4() { abort(); }
void VObj::v00() { abort(); }
void VObj::v01() { abort(); }
void VObj::v02() { abort(); }
void VObj::v03() { abort(); }
void VObj::v04() { abort(); }
static void display(void* item) {
    assert(events==2 && drawn<2 && item==keys[drawn++]);
    if (clearSlot && drawn==2) {
        deferred=viewer->records[0];
        viewer->records[0]=nullptr;
    }
}
void VObj::v05(void* item,void* tag,int id) {
    assert(int(tag)==95 && !id);
    display(item);
}
void fnv_00d65750::Listener::FUN_v5(void* item,int tag,int id) {
    assert(tag==71 && id==*(int*)item);
    display(item);
}
static void run(bool shape, bool borrowed, bool replace) {
    ViewerWorlds state{};
    viewer=&state;
    clearSlot=replace;
    actor=drawn=events=buffers=0;
    hkpEntityListener listener;
    state.entityTable=*reinterpret_cast<void**>(&listener);
    VObj radius;
    fnv_00d65750::Listener shapes;
    *reinterpret_cast<void**>(&state.prefix[0x18])=shape?(void*)&shapes:(void*)&radius;
    ViewerWorld a{}, b{};
    auto* first=reinterpret_cast<hkpWorld*>(&a);
    auto* second=reinterpret_cast<hkpWorld*>(&b);
    hkpEntity* entities[]={(hkpEntity*)1,(hkpEntity*)2,(hkpEntity*)3,(hkpEntity*)4};
    ViewerIsland islands[3]{};
    ViewerIsland* slots[]={islands,islands+1};
    for (int i=0; i<3; ++i) islands[i].entities.setOwnedData(entities+i, i==2?2:1, 0x80000002);
    a.active.setOwnedData(slots,1,0x80000001);
    a.inactive.setOwnedData(slots+1,1,0x80000001);
    a.fixed=&islands[2];
    ContextView ctx{};
    ctx.worlds.setOwnedData(&first,1,0x80000001);
    state.context=&ctx;
    ViewerRecord* table[2]{};
    state.records.setOwnedData(table,0,0x80000002);
    auto proc=(char*)viewer+8;
    auto observer=(char*)viewer+0x20;
    if (shape) {
        reinterpret_cast<FUN_00d65f70_class*>(proc)->ProcessEntries_00d65f70();
        reinterpret_cast<Adjustor*>(observer)->ForwardCall_00d65fb0(second);
    } else {
        reinterpret_cast<D68FC0Listener*>(proc)->ProcessEntries_00d68fc0();
        reinterpret_cast<Outer*>(observer)->HkpConvexRadiusViewer_addWorld_Thunk(second);
    }
    assert(actor==4 && state.records.getSize()==2 && blocks==2);
    assert(table[0]->world==first && table[1]->world==second);
    auto remove=[&](hkpWorld* w) {
        if (shape) reinterpret_cast<FUN_00d66160_cls*>(observer)->UpdateFields_00d66160(int(w));
        else reinterpret_cast<Sub*>(observer)->UpdateFields_00d69160(int(w));
    };
    remove(nullptr);
    assert(!events && blocks==2 && !drawn);
    auto& ids=table[0]->ids;
    ids.setOwnedData(keys,2,0x80000003);
    if (!borrowed) {
        ids.m_iCapacityState=0x40000003;
        owned=keys;
    }
    remove(first);
    assert(state.records.getSize()==1 && table[0]->world==second);
    assert(current==first && events==2 && drawn==2);
    assert(buffers==(!borrowed && !replace));
    if (replace) {
        assert(blocks==2 && deferred && deferred->ids.getSize()==0);
        deferred->~ViewerRecord();
        hkMemoryRouter::getInstance().heap().blockFree(deferred,16);
        deferred=nullptr;
    }
    events=0;
    remove(second);
    assert(events==2 && current==second && !blocks && !state.records.getSize());
}
int main() {
    for (int i=0;i<2;++i) {
        run(i,false,false);
        run(i,true,false);
        run(i,true,true);
    }
}
'''


if __name__ == '__main__':
    run()
