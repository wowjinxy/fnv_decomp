"""Storage mesh: test child release and actual array teardown with a recording heap."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_mesh_secondary import MESH


def run():
    s = source(MESH)
    arrays = s[s.index('template <typename T> __forceinline void hkMemoryAllocator::_bufFree'):
               s.index('template <typename T, typename A> __forceinline hkArray<T, A>& hkArray<T, A>::operator=')]
    mesh = s[s.index('namespace fnv_00d4bd60 {'):s.index('class FUN_00d4bbb0 :')]
    entry = s[s.index('namespace fnv_00d4be00 {'):s.index('struct SubpartFlags480')]
    check('mesh_secondary', r'''
#include <cassert>
#include <cstddef>
#include <new>
int logbook[10], n;
void* expected;
void* buffers[3];
struct hkMemoryAllocator {
    template<class T> void _bufFree(void*, int);
    void bufFree(void* p,int size) {
        if (p == buffers[0]) assert(size == 8);
        else if (p == buffers[1]) assert(size == 10);
        else assert(p == buffers[2] && size == 168);
        logbook[n++] = size;
    }
    void blockFree(void* p,int size) { assert(p == expected && size == 0x8040); logbook[n++] = 99; }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter h; return h; }
    hkMemoryAllocator& heap() { static hkMemoryAllocator a; return a; }
};
struct Alloc { hkMemoryAllocator& get(void*) { return hkMemoryRouter::getInstance().heap(); } };
template<class T> struct hkArrayBase {
    T* m_data;
    int m_iElementCount, m_iCapacityState;
    void _clearAndDeallocate(hkMemoryAllocator&);
    int GetLogicalSize() const { return m_iElementCount; }
};
template<class T, class A=Alloc> struct hkArray : hkArrayBase<T> {
    using hkArrayBase<T>::_clearAndDeallocate;
    ~hkArray();
};
struct hkReferencedObject { int id; void removeReference() { logbook[n++] = id; } };
struct hkpShape {
    virtual ~hkpShape() {}
    unsigned short m_memSizeAndFlags, refs;
    int pad[2];
};
struct hkpShapeCollection : hkpShape {
    int more[2];
    ~hkpShapeCollection() override { logbook[n++] = 91; }
};
''' + arrays + mesh + entry + r'''
int main() {
    using namespace fnv_00d4be00;
    hkReferencedObject a{1}, b{2};
    hkReferencedObject* ptrs[] = {&a,&b};
    unsigned short indices[5]{};
    fnv_00d4bd60::hkD4BD::TriangleD4BD tris[3]{};
    buffers[0] = ptrs; buffers[1] = indices; buffers[2] = tris;
    for (int flags=0; flags<4; ++flags) for (int mask=0; mask<8; ++mask) {
        alignas(16) unsigned char buf[128]{};
        auto* item = new(buf) FUN_00d4be00_cls{};
        item->m_memSizeAndFlags = 0x8040;
        item->m_children.m_data = ptrs;
        item->m_children.m_iElementCount = 2;
        item->m_children.m_iCapacityState = 2 | (mask&1 ? 0x80000000 : 0);
        item->m_kMaterialIndices.m_data = indices;
        item->m_kMaterialIndices.m_iCapacityState = 5 | (mask&2 ? 0x80000000 : 0);
        item->m_kTriangles.m_data = tris;
        item->m_kTriangles.m_iCapacityState = 3 | (mask&4 ? 0x80000000 : 0x40000000);
        expected = item;
        n = 0;
        assert(reinterpret_cast<StorageMeshContainerEntry*>(buf+16)->Destroy(flags) == expected);
        int i = 0;
        assert(logbook[i++] == 1 && logbook[i++] == 2);
        if (!(mask&1)) assert(logbook[i++] == 8);
        if (!(mask&2)) assert(logbook[i++] == 10);
        if (!(mask&4)) assert(logbook[i++] == 168);
        assert(logbook[i++] == 91);
        if (flags&1) assert(logbook[i++] == 99);
        assert(n == i);
    }
}
''')


if __name__ == '__main__':
    run()
