"""Run production Win32 multibound viewer methods on isolated shape fixtures."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rtti_owners import MAIN


def run():
    meta = source('tools/x64/fnv_native_cell_bounds.inl')
    obj = source('tools/x64/fnv_native_niobject.inl')
    viewer = source(MAIN + 'niviewerstrings.cpp')
    names = [line for line in meta.splitlines() if line.startswith('const NiRTTI cell') and
             any(key in line for key in ('ShapeType(', 'BoxType(', 'SphereType(', 'CapsuleType('))]
    assert len(names) == 5
    check('bound_viewers', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include "fnv_native_nirtti.inl"
#include "fnv_native_viewer_strings.inl"
#include "NiMatrix3.h"
#include "NiViewerStrings.h"
int live;
void* _NiMalloc_00aa1070(unsigned n) { ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { if (p) --live; free(p); }
template<class T> class NiTPrimitiveArray {
public:
    T* m_pBase{};
    unsigned short m_usMaxSize{}, m_usSize{}, m_usESize{}, m_usGrowBy{1};
};
struct NiObject {
    static const NiRTTI ms_RTTI;
    int calls{};
    virtual void GetViewerStrings(NiViewerStringsArray*) { ++calls; }
};
const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);
struct BSMultiBoundShape : NiObject {
    int flags{};
    virtual bool BSMultiBoundSphere_QPointWithin(NiPoint3*);
    virtual void SetGridPosition(const NiPoint3&);
    const NiRTTI* GetRTTI() const;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundAABB : BSMultiBoundShape {
    NiPoint3 Center, HalfExtents;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
    float axis[3][3]{{1,2,3},{4,5,6},{7,8,9}};
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundSphere : BSMultiBoundShape {
    NiPoint3 Center;
    float Radius=4.5f;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundCapsule : BSMultiBoundShape {
    NiPoint3 PointA, PointB;
    float Radius=2.5f;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
''', *names,
        method(meta, 'bool BSMultiBoundShape::BSMultiBoundSphere_QPointWithin('),
        method(meta, 'void BSMultiBoundShape::SetGridPosition('),
        method(viewer, 'char* NiViewerStrings_NiGetViewerString_Title('),
        method(viewer, 'char* __cdecl NiGetViewerString_00a7d550('),
        method(obj, 'void AppendViewerString('),
        method(obj, 'void AppendNativeViewerTitle('),
        method(source(MAIN + 'nipoint3.cpp'), 'char* NiPoint3::GetViewerString_00a59af0('),
        method(source(MAIN + 'console/nimatrix3.cpp'), 'char* NiMatrix3::GetViewerString('), r'''
#include "fnv_win32_bound_viewers.inl"
#include <initializer_list>
void point(NiPoint3& p, float x) { p.x=x; p.y=x+1; p.z=x+2; }
void expect(NiObject& shape, std::initializer_list<const char*> lines) {
    NiViewerStringsArray a;
    AppendViewerString(a, nullptr); // Leave an empty slot before the first line.
    shape.GetViewerStrings(&a);
    assert(shape.calls==1 && a.m_pBase[0]==nullptr);
    assert(a.m_usSize==lines.size()+1 && a.m_usESize==lines.size());
    unsigned i=1;
    for (auto line : lines) {
        assert(!strcmp(line,a.m_pBase[i]));
        _NiFree_00aa10f0(const_cast<char*>(a.m_pBase[i++]));
    }
    _NiFree_00aa10f0(a.m_pBase);
    assert(!live);
}
int main() {
    BSMultiBoundShape base;
    assert(base.GetRTTI()==&cellShapeType);
    expect(base,{});
    BSMultiBoundAABB box;
    point(box.Center,1); point(box.HalfExtents,4);
    expect(box,{"--- BSMultiBoundAABB ---","Center = (1,2,3)","Half Extents = (4,5,6)"});
    BSMultiBoundOBB obb;
    point(obb.Center,1); point(obb.HalfExtents,4);
    expect(obb,{"--- BSMultiBoundAABB ---","Center = (1,2,3)","Half Extents = (4,5,6)",
                "--- BSMultiBoundOBB ---","Axis = ((1,2,3),(4,5,6),(7,8,9))"});
    BSMultiBoundSphere sphere;
    point(sphere.Center,-1);
    expect(sphere,{"--- BSMultiBoundSphere ---","Center = (-1,0,1)","Radius = 4.5"});
    BSMultiBoundCapsule capsule;
    point(capsule.PointA,-2); point(capsule.PointB,2);
    BSMultiBoundShape& shape = capsule;
    shape.flags = 31;
    NiPoint3 target;
    point(target,100);
    assert(!shape.BSMultiBoundSphere_QPointWithin(&capsule.PointA));
    assert(!shape.BSMultiBoundSphere_QPointWithin(nullptr));
    shape.SetGridPosition(target);
    assert(shape.flags == 31 && target.x == 100 && target.y == 101 && target.z == 102);
    // Check both endpoints and radius through the production viewer after the call.
    expect(capsule,{"--- BSMultiBoundCapsule ---","PointA = (-2,-1,0)",
                    "PointB = (2,3,4)","Radius = 2.5"});
}
''']))


if __name__ == '__main__':
    run()
