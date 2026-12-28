"""Win32 sphere constructor, five-slot dispatch, production subdivision and release."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x64_quaternion_matrix import ROTATION
from x86_display_convex import BASE
from x86_display_sphere import SPHERE, RECURSE, MESH


def run():
    sphere, recurse, mesh, base, rotation = map(source, (SPHERE, RECURSE, MESH, BASE, ROTATION))
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    arrays = (ROOT / 'tools/x64/fnv_win32_hk_display_read.inl').read_text()
    check('display_sphere', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include <cmath>\n#include <stdexcept>\n#include <algorithm>',
        sphere.replace('../../../../../include/', ''),
        recurse.replace('../../../../../include/', ''),
        mesh.replace('../../../../../include/', ''),
        '#include "hkRotation.h"',
        method(rotation, 'struct FUN_00cd4d90_cls\n') + ';',
        rotation[rotation.index('static const __m128 DAT_010c7180'):rotation.index('void hkRotation::setAxisAngle(')],
        '#include "fnv_win32_hk_byte_array.inl"',
        arrays[arrays.index('__forceinline hkGeometry::hkGeometry()'):arrays.index('// @fnv 0x00ddabe0')],
        base,
        'static thread_local hkMemoryRouter* threadRouter = nullptr;',
        memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator()'):memory.index('// 0x00C85730/50/60')],
        TEST,
    ]))


TEST = r'''
__m128 FnvHavok::identity = _mm_setr_ps(0,0,0,1);
void hkReferencedObject::operator delete(void*) { abort(); }
const hkClass* hkReferencedObject::getClassType() const { return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*,const hkClass*) const { abort(); }
struct Heap : hkMemoryAllocator {
    int live = 0, lastFree = 0;
    void* blockAlloc(int n) override {
        assert(n > 0);
        auto* p = _aligned_malloc(n,16);
        ++live;
        std::memset(p,0xcc,n);
        return p;
    }
    void blockFree(void* p,int n) override {
        assert(live > 0 && p);
        --live;
        lastFree = n;
        _aligned_free(p);
    }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    for (float radius : {0.f, 1.f, 2.75f}) {
        float packet[] = {1,2,3,radius};
        auto* sphere = static_cast<FUN_00e0af50*>(FnvPhysics::createSphere(packet,9,7));
        FUN_00da2560* display = sphere;
        assert(heap.live == 1 && display->type == 1 && !display->geometry);
        assert(display->m_memSizeAndFlags == 128 && display->m_referenceCount == 1);
        assert(!memcmp(packet,&sphere->m_vec,16) && !memcmp(packet,display->transform+12,16));
        assert(sphere->m_kPointA == 9 && sphere->m_kPointB == 7);
        for (int i=0;i<3;++i)
            for (int j=0;j<3;++j) assert(display->transform[i*4+j] == float(i == j));
        hkArray<hkVector4> lines;
        display->lines(lines, heap);
        assert(!lines.GetLogicalSize() && !display->geometry);
        display->buildGeometry();
        auto* geometry = display->geometry;
        assert(geometry && heap.live == 4);
        auto& v = geometry->m_vertices;
        auto& t = geometry->m_triangles;
        assert(v.GetLogicalSize() == 312 && t.GetLogicalSize() == 320);
        bool used[312]{};
        for (int i=0;i<320;++i) {
            auto& face=t[i];
            for (int index : {face.m_a,face.m_b,face.m_c}) {
                assert(index >= 0 && index < 312);
                used[index]=true;
            }
            assert(face.m_a!=face.m_b && face.m_a!=face.m_c && face.m_b!=face.m_c);
        }
        for (int i=0;i<312;++i) {
            auto* p=v[i].m_vComponents.m128_f32;
            assert(used[i] && p[3]==0);
            assert(std::fabs(std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2])-radius) < 0.00001f);
        }
        delete display;
        assert(heap.live == 0 && heap.lastFree == 128);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
