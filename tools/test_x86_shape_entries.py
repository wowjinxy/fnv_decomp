"""Exercise the Win32 mesh deleting entry and nested reference cleanup."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_shape_entries import MESH, STAGE, STORAGE


def run():
    mesh, stage, storage = map(source, (MESH, STAGE, STORAGE))
    arrays = mesh[mesh.index('template <typename T> __forceinline void hkArrayBase<T>::clear()'):
                  mesh.index('template <typename T> __forceinline void hkArrayBase<T>::GrowArrayCapacity')]
    parts = mesh[mesh.index('void fnv_00d56e00::Elem40::ProcessEntries_00d56800()'):
                 mesh.index('}  // namespace fnv_00d56e00')]
    wrapper = stage[stage.index('struct TailTarget;'):stage.index('namespace fnv_00d4b3b0')]
    element = storage[storage.index('struct FUN_00d56800 :'):storage.index('struct FUN_00d56e00 :')]
    check('mesh_entries', r'''
#include <cassert>
#include "fnv_win32_mesh_part.h"
namespace fnv_00d56e00 {
extern "C" {
char DAT_010d0ecc[1], DAT_010d0ea8[1], DAT_010c6fb0[1], DAT_0102e388[1];
}
}
int events;
void* addresses[8];
int sizes[8];
void record(void* p, int bytes) {
    assert(events < 8);
    addresses[events] = p;
    sizes[events++] = bytes;
}
class hkReferencedObject {
public:
    void removeReference() { record(this, -1); }
};
struct hkMemoryAllocator {
    void bufFree(void* p, int bytes) { record(p, bytes); }
    void blockFree(void* p, int bytes) { record(p, -bytes); }
} heap;
struct hkMemoryRouter {
    hkMemoryAllocator* m_heap = &::heap;
    hkMemoryAllocator& heap() { return *m_heap; }
    static hkMemoryRouter& getInstance() { static hkMemoryRouter r; return r; }
};
hkMemoryRouter* audio() { return &hkMemoryRouter::getInstance(); }
template<class T> struct hkArrayBase {
    T* m_data;
    int m_iElementCount;
    unsigned m_iCapacityState;
    int getCapacity() { return m_iCapacityState & 0x3fffffff; }
    void clear();
    void _clearAndDeallocate(hkMemoryAllocator&);
    void clearAndDeallocate() { _clearAndDeallocate(heap); }
};
template<class T> using hkArray = hkArrayBase<T>;
''' + arrays + wrapper + element + parts + r'''
}
using namespace fnv_00d56e00;
int main() {
    hkReferencedObject a, b;
    for (unsigned flags=0; flags<4; ++flags) {
        events = 0;
        hkReferencedObject* owned[] = {&a, nullptr};
        hkReferencedObject* borrowed[] = {&b};
        Elem40 p[2]{};
        p[0].data=owned; p[0].count=2; p[0].capacityFlags=0x40000002;
        p[1].data=borrowed; p[1].count=1; p[1].capacityFlags=0x80000001;
        p[0].tail[7]=p[1].head[0]=99;
        short ids[3]{};
        Elem60 t[1]{};
        Obj obj{};
        obj.allocationSize=0x8200;
        obj.mb4={t,1,1}; obj.mc0={p,2,2}; obj.mcc={ids,1,3};
        auto entry=reinterpret_cast<MeshEntry*>(&obj.m_vtbl10);
        assert(entry->Destroy(flags)==&obj);
        assert(events==6+(flags&1));
        void* expected[]={ids,&a,owned,&b,p,t,&obj};
        int bytes[]={6,-1,8,-1,128,96,-0x8200};
        for (int i=0;i<events;i++) assert(addresses[i]==expected[i] && sizes[i]==bytes[i]);
        assert(!owned[0] && !owned[1] && !borrowed[0]);
        for (auto& part:p) assert(!part.data && !part.count && part.capacityFlags==0x80000000);
        assert(p[0].tail[7]==99 && p[1].head[0]==99);
        assert(!obj.mc0.m_data && !obj.mb4.m_data && !obj.mcc.m_data);
        assert(obj.m_vtbl==DAT_0102e388 && obj.m_vtbl10==DAT_010c6fb0);
    }
    events=0;
    hkReferencedObject* slot=&b;
    {
        FUN_00d56800 part{};
        part.data=&slot; part.count=1; part.capacityFlags=0x80000001;
        Object_InvokeVirtualMethod_00d4b380(reinterpret_cast<TailTarget*>(&part));
        assert(!slot && events==1 && addresses[0]==&b);
    }
    assert(events==1);
}
''')


if __name__ == '__main__':
    run()
