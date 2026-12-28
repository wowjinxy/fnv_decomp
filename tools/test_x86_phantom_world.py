"""Exercise generated phantom viewer lifetime with instrumented listener endpoints."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_phantom_world import PHANTOM


def run():
    s = source(PHANTOM)
    start = s.index('namespace FUN_00d66490 {')
    viewer = s[start:s.index('extern "C" void _ReadWriteBarrier', start)]
    creator = s[s.index('// @fnv 0x00d66770'):]
    check('phantom_world', r'''
#include <cassert>
#include <cstddef>
#include <new>

template<class T> struct hkArray { T* m_data; int m_iElementCount, capacity; };
struct hkpPhantom { int id; };
struct hkpWorld { char pad[0x110]; hkArray<hkpPhantom*> m_phantoms; };
struct hkReferencedObject { virtual ~hkReferencedObject() {} int refs; };
struct hkProcess {
    virtual ~hkProcess() {}
    virtual void init() = 0;
    virtual int GetOperationType() = 0;
    int fields[5];
};
struct hkpPhysicsContextWorldListener {
    virtual ~hkpPhysicsContextWorldListener() {}
    virtual void WorldAddedCallback(hkpWorld*) = 0;
    virtual void WorldRemovedCallback(hkpWorld*) = 0;
};
struct hkpPhantomListener {
    virtual ~hkpPhantomListener() {}
    virtual void PhantomAddedCallback(hkpPhantom*) = 0;
    virtual void PhantomRemovedCallback(hkpPhantom*) = 0;
};
struct hkpWorldPostSimulationListener {
    virtual ~hkpWorldPostSimulationListener() {}
    virtual void postSimulationCallback(hkpWorld*) = 0;
};
static char* owner;
static hkpWorld worlds[2];
static int events[32], count;
namespace FnvPhysics {
struct ContextView { char pad[0x6c]; hkArray<hkpWorld*> worlds; };
void attach(hkpWorld* w, hkpWorldPostSimulationListener* l) {
    assert((char*)l == owner + 0x2c);
    events[count++] = 20 + int(w-worlds);
}
void detach(hkpWorld* w, hkpWorldPostSimulationListener* l) {
    assert((char*)l == owner + 0x2c);
    events[count++] = -20 - int(w-worlds);
}
}
namespace FnvWorld {
void addPhantomListener(hkpWorld* w, hkpPhantomListener* l) {
    assert((char*)l == owner + 0x28);
    events[count++] = 10 + int(w-worlds);
}
void removePhantomListener(hkpWorld* w, hkpPhantomListener* l) {
    assert((char*)l == owner + 0x28);
    events[count++] = -10 - int(w-worlds);
}
}
struct hkProcessFactory { struct Contexts { FnvPhysics::ContextView* context; }; };
struct hkpWorldViewerBase : hkReferencedObject, hkProcess, hkpPhysicsContextWorldListener {
    void* m_iValueAtOffset0C;
    explicit hkpWorldViewerBase(const void* contexts)
        : m_iValueAtOffset0C(static_cast<const hkProcessFactory::Contexts*>(contexts)->context) {
        owner = (char*)this;
    }
};
int DAT_01268ff0 = 19;
''' + viewer + creator + r'''
namespace FUN_00d66490 {
void hkpPhantomDisplayViewer::PhantomAddedCallback(hkpPhantom* p) {
    assert((char*)this == owner);
    events[count++] = p->id;
}
void hkpPhantomDisplayViewer::PhantomRemovedCallback(hkpPhantom* p) {
    assert((char*)this == owner);
    events[count++] = -p->id;
}
void hkpPhantomDisplayViewer::postSimulationCallback(hkpWorld*) { assert(false); }
}
int main() {
    hkProcess* p = CreateNativehkpPhantomDisplayViewer({nullptr});
    assert((char*)p == owner + 8 && p->GetOperationType() == 19);
    p->init();
    delete p;
    assert(count == 0);
    hkpPhantom a{1}, b{2};
    hkpPhantom* phantoms[] = {&a, &b};
    worlds[0].m_phantoms = {phantoms,2,2};
    hkpWorld* items[] = {worlds, worlds+1};
    FnvPhysics::ContextView context = {};
    context.worlds = {items,2,2};
    p = CreateNativehkpPhantomDisplayViewer({&context});
    p->init();
    auto* listener = reinterpret_cast<hkpPhysicsContextWorldListener*>(owner+0x20);
    listener->WorldRemovedCallback(worlds);
    listener->WorldAddedCallback(worlds);
    delete p;
    int expected[] = {10,20,1,2,11,21, -10,-20,-1,-2, 10,20,1,2, -10,-20,-1,-2,-11,-21};
    assert(count == sizeof(expected)/sizeof(*expected));
    for (int i=0; i<count; i++) assert(expected[i] == events[i]);
}
''')


if __name__ == '__main__':
    run()
