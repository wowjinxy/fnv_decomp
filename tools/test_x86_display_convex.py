"""Win32 convex display ABI, geometry cache, wireframe pairs and sized release."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_display_convex import BASE, CONVEX, RAW, CONTACT, DELETE


def run():
    convex, base, raw, contact, cleanup = map(source, (CONVEX, BASE, RAW, CONTACT, DELETE))
    arrays = (ROOT / 'tools/x64/fnv_win32_hk_display_read.inl').read_text()
    check('display_convex', '\n'.join([
        '#include <cassert>\n#include <cstdlib>',
        convex.replace('../../../../../include/', ''),
        '#include "fnv_win32_hk_byte_array.inl"',
        arrays[arrays.index('__forceinline hkGeometry::hkGeometry()'):arrays.index('// @fnv 0x00ddabe0')],
        base,
        method(raw, '// @fnv 0x00ddfc30'),
        contact[contact.index('struct FUN_00de4340_cls'):contact.index('// Lazily allocates a pair block')],
        method(contact, '// @fnv 0x00de4340'),
        cleanup[cleanup.index('struct FUN_00d58ce0_Class'):cleanup.index('extern double DAT_010229c0;', cleanup.index('struct FUN_00d58ce0_Class'))],
        HEAP, TEST,
    ]))


HEAP = r'''
void hkReferencedObject::operator delete(void*) { abort(); }
const hkClass* hkReferencedObject::getClassType() const { return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*,const hkClass*) const { abort(); }
hkMemoryAllocator::~hkMemoryAllocator() {}
void* hkMemoryAllocator::bufAlloc(int&) { abort(); }
void hkMemoryAllocator::bufFree(void*,int) { abort(); }
void* hkMemoryAllocator::bufRealloc(void*,int,int&) { abort(); }
void hkMemoryAllocator::blockAllocBatch(void**,int,int) { abort(); }
void hkMemoryAllocator::blockFreeBatch(void**,int,int) { abort(); }
bool hkMemoryAllocator::canAllocSingleBlock(int) { abort(); }
bool hkMemoryAllocator::canAllocTotal(int) { abort(); }
void hkMemoryAllocator::resetPeakMemoryStatistics() { abort(); }
static int allocated, nfree, order[16];
static bool failMesh;
static void* freed[16];
struct Heap : hkMemoryAllocator {
    void* blockAlloc(int n) override {
        assert(n == 24 || n == 96);
        ++allocated;
        if (n == 24 && failMesh) return nullptr;
        void* p = _aligned_malloc(n,16);
        memset(p,0xcd,n);
        return p;
    }
    void blockFree(void* p,int n) override {
        freed[nfree] = p; order[nfree++] = n;
        _aligned_free(p);
    }
    void bufFree(void* p,int n) override {
        freed[nfree] = p; order[nfree++] = n;
    }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
static Heap heap;
hkMemoryRouter* hkMemoryRouter::getInstancePtr() {
    alignas(16) static unsigned char storage[sizeof(hkMemoryRouter)];
    auto* router = reinterpret_cast<hkMemoryRouter*>(storage);
    router->setHeap(&::heap);
    return router;
}
hkMemoryRouter& hkMemoryRouter::getInstance() { return *getInstancePtr(); }
'''

TEST = r'''
static HkDisplayConvexObj* slots[2];
static int grows;
void hkArrayUtil::_reserveMore(hkMemoryAllocator& a,void* p,int n) {
    auto* out = static_cast<HkArrayRaw*>(p);
    assert(n == 4 && &a == &heap && out->m_iArrayLength == 0);
    ++grows;
    out->m_pData = slots;
    out->m_uCapFlags = 0x80000002;
}
int main() {
    FUN_00ddfc30_cls builder{};
    HkArrayRaw out{nullptr,0,0x80000000u};
    auto* p = builder.hkpShapeDisplayBuilder_getCurrentRawGeometry(&out);
    assert(p && p == slots[0] && p == builder.m_pConvex && grows == 1);
    assert(p == builder.hkpShapeDisplayBuilder_getCurrentRawGeometry(&out));
    assert(allocated == 2 && out.m_iArrayLength == 1);
    auto* display = reinterpret_cast<FUN_00da2560*>(p);
    assert(display->m_referenceCount == 1 && display->m_memSizeAndFlags == 96);
    assert(display->type == 6);
    for (int i=0;i<16;++i)
        assert(display->transform[i] == float(i == 0 || i == 5 || i == 10));
    display->buildGeometry();
    auto* mesh = display->geometry;
    assert(mesh && !mesh->m_vertices.m_data && !mesh->m_triangles.m_data);
    assert(mesh->m_vertices.m_iCapacityState == int(0x80000000u));
    assert(mesh->m_triangles.m_iCapacityState == int(0x80000000u));
    hkGeometry::Triangle triangles[] = {{0,1,2,3},{2,1,0,5}};
    hkVector4 vertices[3], data[12];
    for (int i=0;i<3;++i) vertices[i].m_vComponents = _mm_set1_ps(float(i+10));
    mesh->m_vertices.m_data = vertices;
    mesh->m_vertices.m_iElementCount = 3;
    mesh->m_vertices.m_iCapacityState = 3;
    mesh->m_triangles.m_data = triangles;
    mesh->m_triangles.m_iElementCount = 2;
    mesh->m_triangles.m_iCapacityState = 0x40000002;
    hkArray<hkVector4> lines(data,0,12);
    display->lines(lines,heap);
    const int orderOfPairs[] = {2,1,2,0,1,0, 0,1,0,2,1,2};
    assert(lines.GetLogicalSize() == 12);
    for (int i=0;i<12;++i)
        assert(!memcmp(data+i,vertices+orderOfPairs[i],16));
    delete display;
    assert(nfree == 4 && freed[0] == triangles && order[0] == 32);
    assert(freed[1] == vertices && order[1] == 48);
    assert(freed[2] == mesh && order[2] == 24 && freed[3] == p && order[3] == 96);
    FUN_00de4340_cls radius{};
    failMesh = true;
    auto* q = radius.GetOrCreateConvex(&out);
    assert(q == radius.GetOrCreateConvex(&out) && slots[1] == q && q);
    assert(grows == 1 && allocated == 4 && out.m_iArrayLength == 2);
    auto* empty = reinterpret_cast<FUN_00da2560*>(q);
    assert(!empty->geometry);
    empty->lines(lines, heap);
    assert(lines.GetLogicalSize() == 12);
    auto* entry = reinterpret_cast<FUN_00d58ce0_Class*>(q);
    assert(entry->FUN_00d58ce0(1) == reinterpret_cast<int>(q));
    assert(nfree == 5 && freed[4] == q && order[4] == 96);

    // Shape viewer clears +8 before deleting the wrapper for a borrowed mesh.
    hkGeometry borrowed;
    auto* borrowedView = static_cast<FUN_00da2560*>(FnvPhysics::createConvex(&borrowed));
    assert(borrowedView->geometry == &borrowed);
    borrowedView->geometry = nullptr;
    auto* held = reinterpret_cast<FUN_00d58ce0_Class*>(borrowedView);
    assert(held->FUN_00d58ce0(0) == reinterpret_cast<int>(held));
    assert(nfree == 5);
    _aligned_free(held);
    return 0;
}
'''

if __name__ == '__main__':
    run()
