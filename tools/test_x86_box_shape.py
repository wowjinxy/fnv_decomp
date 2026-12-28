"""Win32 C9DB70..C9DD30 box outputs, independent of unresolved base vtables."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x86_box_shape import OWNER, VERTICES

# The strict build checks the actual virtual slots. This value fixture runs
# their bodies without installing a vtable or invoking the retail constructor.
PREFIX = r'''
#include <cassert>
#include <initializer_list>
#include <cstring>
#include "hkVector4.h"
#include "hkSphere.h"
#include "fnv_win32_box_vertex.h"
using LocalM128 = __m128;
using hkpVertexId = unsigned short;
using hkUint8 = unsigned char;
class hkTransform;
class hkpConvexShape;
struct hkpBoxShape {
    char unused[0x10];
    float m_radius;
    char pad[12];
    hkVector4 m_halfExtents;
    enum { WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED = 2 };
    void GetHalfExtents(hkVector4&) const;
    void getSupportingVertexImpl(const float*, float*);
    void* getCollisionSpheresImpl(LocalM128*) const;
    int GetNumCollisionSpheres() const;
    const hkSphere* GetCollisionSpheres(hkSphere*) const;
    void GetFirstVertex(hkVector4&) const;
    void GetSupportVertex(const hkVector4&, Vector4WithInt24W&) const;
    void GetVerticesFromIds(const hkpVertexId*, int, Vector4WithInt24W*) const;
    int WeldContactPoint(hkpVertexId*, hkUint8&, hkVector4&, const hkTransform*,
                         const hkpConvexShape*, const hkTransform*, hkVector4&) const;
    void GetCentre(hkVector4&) const;
};
static_assert(sizeof(hkpBoxShape)==48 && offsetof(hkpBoxShape,m_halfExtents)==32);
extern "C" const LocalM128 DAT_010c7030[8];
'''

TEST = r'''
static unsigned bits(float f) { unsigned u; memcpy(&u, &f, 4); return u; }
int main() {
    hkpBoxShape box{};
    box.m_halfExtents.m_vComponents = _mm_setr_ps(2,3,5,17);
    box.m_radius = 0.75f;
    hkVector4 first;
    box.GetFirstVertex(first);
    assert(!memcmp(&first,&box.m_halfExtents,16));
    Vector4WithInt24W out[10];
    memset(out, 0x77, sizeof(out));
    box.GetCentre(out[1]);
    for(float f : out[1].elements) assert(bits(f)==0);
    assert(bits(out[2].x)==0x77777777);
    hkSphere spheres[10];
    memset(spheres, 0x55, sizeof(spheres));
    assert(box.GetNumCollisionSpheres()==8);
    assert(box.GetCollisionSpheres(spheres+1)==spheres+1);
    hkpVertexId ids[]={7,1,6,2,0,3,4,5};
    box.GetVerticesFromIds(nullptr,0,nullptr);
    box.GetVerticesFromIds(nullptr,-1,nullptr);
    box.GetVerticesFromIds(ids,8,out+1);
    for (unsigned i=0; i<8; ++i) {
        const auto id=ids[i];
        const auto& result=out[i+1];
        assert(result.x==((id&1)?-2:2) && result.y==((id&2)?-3:3) && result.z==((id&4)?-5:5));
        assert(bits(result.w)==(0x3f000000u|id));
        float sphere[4];
        memcpy(sphere, spheres+1+id, 16);
        assert(!memcmp(sphere,&result,12) && sphere[3]==box.m_radius);
        hkVector4 dir;
        dir.m_vComponents=_mm_setr_ps((id&1)?-0.f:0.f,(id&2)?-4.f:4.f,(id&4)?-2.f:2.f,-1.f);
        Vector4WithInt24W support;
        box.GetSupportVertex(dir, support);
        assert(!memcmp(&result,&support,16));
    }
    for (auto i : {0,9}) {
        for(float f:out[i].elements) assert(bits(f)==0x77777777u);
        for(unsigned j=0;j<16;++j) assert(reinterpret_cast<unsigned char*>(&spheres[i])[j]==0x55);
    }
    hkUint8 count=1;
    assert(box.WeldContactPoint(ids,count,first,nullptr,nullptr,nullptr,out[1])==2);
    assert(count==1 && ids[0]==7 && !memcmp(&first,&box.m_halfExtents,16));
    assert(out[1].x==-2 && bits(out[1].w)==0x3f000007u);
    box.m_halfExtents.x=0.f;
    first.m_vComponents=_mm_setr_ps(-1,1,1,0);
    box.GetSupportVertex(first,out[1]);
    assert(bits(out[1].x)==0x80000000u && bits(out[1].w)==0x3f000000u);
}
'''


def run():
    owner, vertices = unit(OWNER), unit(VERTICES)
    assert 'ZeroResult(' not in vertices
    code = PREFIX + function(owner, 'int __cdecl hkpBoxShape_ReturnConstant_8(')
    code += owner[owner.index('static const LocalM128 boxSignMask'):owner.index('extern const LocalM128 DAT_01017d10;')]
    code += function(owner, 'void hkpBoxShape::GetHalfExtents(')
    code += owner[owner.index('extern "C" const LocalM128 DAT_010c7030[8] ='):owner.index('// Multiplies the half-extents')]
    code += function(owner, 'void* hkpBoxShape::getCollisionSpheresImpl(')
    code += owner[owner.index('// 010C70B4 +2C'):]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='box-output-') as folder:
        work = Path(folder)
        (work / 'owner.cpp').write_text(code + TEST, encoding='ascii')
        (work / 'vertices.cpp').write_text(PREFIX + function(vertices, 'void hkpBoxShape::GetVerticesFromIds('))
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            'owner.cpp', 'vertices.cpp', '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'box corners, IDs, support, weld, bounds and centre passed')


if __name__ == '__main__':
    run()
