"""Win32 box display: 12 wire edges, transformed solid, storage and dispatch."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from test_x86_display_sphere import TEST as SPHERE_TEST
from x86_display_convex import BASE
from x86_display_box import BOX, CTOR, MESH


def run():
    box, ctor, mesh, base = map(source, (BOX, CTOR, MESH, BASE))
    vector = source('src/havok/common/base/math/vector/hkvector4.cpp')
    arrays = (ROOT / 'tools/x64/fnv_win32_hk_display_read.inl').read_text()
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    check('display_box', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include <algorithm>\n#include <stdexcept>\n#include <initializer_list>',
        ctor,
        box[:box.index('extern "C" __m128 _mm_setzero_ps')].replace('../../../../../include/', ''),
        box[box.index('void DisplayBoxVector::setTransformedPos_00c7f640'):],
        mesh.replace('../../../../../include/', ''),
        method(vector, 'void FUN_00c7f640_cls::setTransformedPos_00c7f640('),
        '#include "fnv_win32_hk_byte_array.inl"',
        arrays[arrays.index('__forceinline hkGeometry::hkGeometry()'):arrays.index('// @fnv 0x00ddabe0')],
        base,
        'static thread_local hkMemoryRouter* threadRouter = nullptr;',
        memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator()'):memory.index('// 0x00C85730/50/60')],
        SPHERE_TEST[SPHERE_TEST.index('void hkReferencedObject::operator delete'):SPHERE_TEST.index('int main()')],
        TEST,
    ]))


TEST = r'''
int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        float dims[] = {1,2,3,71};
        auto* box = static_cast<FUN_00de1f50*>(FnvPhysics::createBox(dims));
        FUN_00da2560* display = box;
        assert(heap.live == 1 && !display->geometry && display->type == 2);
        assert(display->m_memSizeAndFlags == 112 && display->m_referenceCount == 1);
        assert(!memcmp(&box->m_vector, dims, 16));
        for (int i=0;i<16;++i)
            assert(display->transform[i] == float(i==0 || i==5 || i==10));
        const float pose[] = {0,1,0,0, -1,0,0,0, 0,0,1,0, 10,20,30,1};
        memcpy(display->transform, pose, sizeof(pose));
        hkArray<hkVector4> lines;
        display->lines(lines,heap);
        assert(lines.GetLogicalSize()==24 && !display->geometry && heap.live==2);
        auto* start = lines.m_data;
        display->lines(lines,heap);
        assert(lines.m_data == start && lines.GetLogicalSize()==24);
        int n=0;
        for(int i=0;i<8;++i)
            for(int bit=1;bit<8;bit*=2) if(!(i&bit))
                for(int k : {i,i|bit}) {
                    float expected[] = {k&2 ? 12.f:8.f,k&1 ? 19.f:21.f,k&4 ? 27.f:33.f,1};
                    assert(!memcmp(&lines[n++],expected,16));
                }
        display->buildGeometry();
        auto& v=display->geometry->m_vertices;
        auto& t=display->geometry->m_triangles;
        assert(v.GetLogicalSize()==8 && t.GetLogicalSize()==12 && heap.live==5);
        for(int i=0;i<8;++i) {
            int k=i^1^((i&2)>>1);
            float expected[] = {k&2 ? 12.f:8.f,k&1 ? 19.f:21.f,k&4 ? 27.f:33.f,1};
            assert(!memcmp(&v[i],expected,16));
        }
        int faces[][3]={{3,2,1},{3,1,0},{6,7,4},{6,4,5},{4,7,3},{4,3,0},
                        {2,6,5},{2,5,1},{7,6,2},{7,2,3},{1,5,4},{1,4,0}};
        for(int i=0;i<12;++i) {
            assert(!memcmp(&t[i],faces[i],12));
            assert(t[i].m_material == -1);
        }
        delete display;
        assert(heap.live==1 && heap.lastFree==112);
    }
    assert(!heap.live);
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
