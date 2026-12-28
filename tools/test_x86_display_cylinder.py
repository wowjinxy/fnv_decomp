"""Win32 D58510: call both cylinder slots using production math and growth."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from test_x86_display_sphere import TEST as SPHERE_TEST
from x64_axis_angle import OWNER
from x86_display_convex import BASE
from x86_display_cylinder import BOX, CTOR, MESH


def run():
    box, ctor, mesh, base, rotation = map(source, (BOX, CTOR, MESH, BASE, OWNER))
    arrays = (ROOT / 'tools/x64/fnv_win32_hk_display_read.inl').read_text()
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    check('display_cylinder', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include <algorithm>\n#include <stdexcept>\n#include <cmath>',
        '#include "fnv_win32_display_base.h"\n#include "fnv_win32_display_cylinder.h"\n#include <cstring>',
        '#include "hkRotation.h"\n#include "hkTransform.h"',
        ctor[ctor.index('void __stdcall nullsub_78('):ctor.index('#include <xmmintrin.h>')],
        box[box.index('struct __declspec(align(16)) Vector4D22DC0'):box.index('void DisplayBoxVector::setTransformedPos_00c7f640')],
        mesh.replace('../../../../../include/', ''),
        rotation[rotation.index('struct FUN_00cb2450_cls'):],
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
    for (int axis=0;axis<3;++axis) {
        float a[]={3,5,7,0}, b[]={3,5,7,0};
        a[axis]+=6;
        int heights=axis+1;
        auto* cylinder=static_cast<FUN_00d58510*>(FnvPhysics::createCylinder(a,b,2,9,heights));
        FUN_00da2560* display=cylinder;
        assert(display->type==9 && display->m_memSizeAndFlags==144 && display->m_referenceCount==1);
        assert(!memcmp(a,&cylinder->m_kA,16) && !memcmp(b,&cylinder->m_kB,16));
        assert(cylinder->m_iA==9 && cylinder->m_iB==heights && cylinder->m_fBoundRadius==2);
        hkArray<hkVector4> lines;
        display->lines(lines,heap);
        assert(!lines.GetLogicalSize() && !display->geometry && heap.live==1);
        display->buildGeometry();
        auto& v=display->geometry->m_vertices;
        auto& t=display->geometry->m_triangles;
        int stride=heights+1;
        assert(heap.live==4 && v.GetLogicalSize()==2+9*stride && t.GetLogicalSize()==18*stride);
        assert(!memcmp(&v[0],b,16) && !memcmp(&v[1],a,16));
        for (int i=2;i<v.GetLogicalSize();++i) {
            float* p=v[i].m_vComponents.m128_f32;
            float x=p[(axis+1)%3]-b[(axis+1)%3], y=p[(axis+2)%3]-b[(axis+2)%3];
            assert(std::fabs(x*x+y*y-4)<0.0001f);
            assert(std::fabs(p[axis]-b[axis]-6.f*((i-2)%stride)/heights)<0.0001f);
        }
        int edges[40][40]{};
        for(int i=0;i<t.GetLogicalSize();++i) {
            auto& f=t[i];
            assert(f.m_material==-1);
            int face[]={f.m_a,f.m_b,f.m_c,f.m_a};
            for(int k=0;k<3;++k) assert(face[k]>=0 && face[k]<v.GetLogicalSize() && face[k]!=face[k+1]);
            for(int k=0;k<3;++k) ++edges[face[k]][face[k+1]];
        }
        for(int i=0;i<v.GetLogicalSize();++i)
            for(int j=0;j<v.GetLogicalSize();++j)
                assert(edges[i][j]==edges[j][i] && edges[i][j]<=1);
        delete display;
        assert(!heap.live && heap.lastFree==144);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
