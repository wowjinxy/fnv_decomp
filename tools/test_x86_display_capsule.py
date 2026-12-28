"""Win32 D22DC0/D22D70 and the full DA16D0 mesh provider."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from test_x86_display_sphere import TEST as SPHERE_TEST
from x64_axis_angle import OWNER
from x86_display_convex import BASE
from x86_display_capsule import CTOR, MESH, SLOTS, STREAM, SHAPES


def run():
    ctor, mesh, slots, base, rotation, stream = map(source, (CTOR, MESH, SLOTS, BASE, OWNER, STREAM))
    water = source('src/fallout_shared/havok/teswaterlistener_o2_variant_od_oy_noo2_variant.cpp')
    gravity = source('src/havok/physics/utilities/weapons/hkpgravitygun_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp')
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    assert 'FnvPhysics::createCapsule(&s->getVertex(1), &s->getVertex(0), s->getRadius(), 6, 1)' in source(SHAPES)
    check('display_capsule', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include <algorithm>\n#include <stdexcept>\n#include <cmath>',
        mesh.replace('../../../../../include/', ''),
        next(s for s in water.splitlines() if 'extern const __m128 DAT_010c71e0 =' in s),
        method(water, 'void hkVector4::broadcast(int i)'),
        method(water, 'void hkVector4::setAddMul4(const hkVector4& a, const hkVector4& b, const hkVector4& r)'),
        method(gravity, 'void hkVector4::setTransformedPos_00c7f640('),
        rotation[rotation.index('struct FUN_00cb2450_cls'):],
        ctor[ctor.index('#include "fnv_win32_capsule_layout.h"'):ctor.index('#include "fnv_win32_hk_constraint_array.inl"')],
        slots[slots.index('#include "fnv_win32_capsule_layout.h"'):slots.index('extern "C"\n{')],
        '#include "fnv_win32_hk_byte_array.inl"',
        'hkGeometry::~hkGeometry() = default;',
        base,
        'static thread_local hkMemoryRouter* threadRouter = nullptr;',
        memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator()'):memory.index('// 0x00C85730/50/60')],
        SPHERE_TEST[SPHERE_TEST.index('void hkReferencedObject::operator delete'):SPHERE_TEST.index('int main()')],
        STREAM_INPUT,
        stream[stream.index('    case 8: {'):stream.index('    case 9: {')],
        TEST,
    ]))


STREAM_INPUT = r'''
using hkReal = float;
struct hkDisplayGeometry;
struct Packet {
    int at=0;
    void ReadTransform(hkTransform& t) {
        assert(at++ == 0);
        t.m_row0=_mm_setr_ps(1,0,0,0);
        t.m_row1=_mm_setr_ps(0,1,0,0);
        t.m_row2=_mm_setr_ps(0,0,1,0);
        t.m_row3=_mm_setr_ps(5,4,3,1);
    }
    float readFloat32(){assert(at++ == 1);return 2.f;}
    void ReadVector4(hkVector4& p) {
        assert(at==2 || at==3);
        p.set(at++ == 2 ? 1.f:7.f,2,3,0);
    }
    int readInt32(){assert(at==4 || at==5);return at++ == 4 ? 8:3;}
    void read(hkDisplayGeometry*& geometry) {
        switch(8) {
'''

TEST = r'''
        }
    }
};
int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    for (int test=0;test<3;++test) {
        float a[]={1,2,3,0}, b[]={1,2,9,0};
        if (test==2) b[2]=3;
        bool streamed=test==1;
        int sides=streamed ? 8:6, heights=streamed ? 3:1;
        FUN_00da2560* display;
        if(streamed) {
            Packet packet;
            hkDisplayGeometry* g=nullptr;
            packet.read(g);
            assert(packet.at==6);
            display=reinterpret_cast<FUN_00da2560*>(g);
        } else {
            display=static_cast<FUN_00da2560*>(FnvPhysics::createCapsule(a,b,2.f,sides,heights));
        }
        assert(display->type==8 && !display->geometry && heap.live==1);
        assert(display->m_memSizeAndFlags==144 && display->m_referenceCount==1);
        auto* c=static_cast<hkDisplayCapsule*>(display);
        assert(c->m_iA==sides && c->m_iB==heights && c->m_fBoundRadius==2);
        hkArray<hkVector4> lines;
        display->lines(lines,heap);
        assert(!lines.GetLogicalSize() && heap.live==1);
        void* inner=FnvPhysics::capsuleMesh(display);
        assert(inner && display->geometry==inner && heap.live==4);
        auto& v=display->geometry->m_vertices;
        auto& t=display->geometry->m_triangles;
        int rings=heights+2*(sides/2)-1;
        assert(v.GetLogicalSize()==2+rings*sides && t.GetLogicalSize()==2*rings*sides);
        int edges[84][84]{};
        for(int i=0;i<t.GetLogicalSize();++i) {
            auto& f=t[i];
            assert(f.m_material==-1);
            int face[]={f.m_a,f.m_b,f.m_c,f.m_a};
            for(int j=0;j<3;++j) assert(face[j]>=0 && face[j]<v.GetLogicalSize() && face[j]!=face[j+1]);
            for(int j=0;j<3;++j) ++edges[face[j]][face[j+1]];
        }
        for(int i=0;i<v.GetLogicalSize();++i) {
            for(int j=0;j<v.GetLogicalSize();++j)
                assert(edges[i][j]==edges[j][i] && edges[i][j]<=1);
            float* p=v[i].m_vComponents.m128_f32;
            float x=p[0]-(streamed ? 6:1), y=p[1]-(streamed ? 6:2), z=p[2]-(streamed ? 6:3);
            if(streamed) x-=std::clamp(x,0.f,6.f);
            if(test==0) z-=std::clamp(z,0.f,6.f);
            assert(std::fabs(x*x+y*y+z*z-4)<0.0001f);
        }
        delete display;
        assert(!heap.live && heap.lastFree==144);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
