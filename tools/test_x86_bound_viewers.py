"""Run production Win32 multibound queries and viewer methods on isolated shape fixtures."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rtti_owners import MAIN


def debug_slots(suffix):
    header = source(f'include/BSMultiBound{suffix}.h')
    rows = [line for line in header.splitlines() if any(name in line for name in (
        'vf43(', 'GetDebugGeomShapeSize(', 'CheckBound(const NiBound&)', 'GetNiBound(NiBound&)',
        'WithinFrustum(const NiFrustumPlanes&)', 'MakeDebugGeom(NiLines*'))]
    assert len(rows) == (5 if suffix == 'OBB' else 7)
    return '\n'.join(rows)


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
#include "NiBound.h"
#include "NiFrustumPlanes.h"
#include "NiColorA.h"
#include <limits>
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
struct NiGeometryData { NiPoint3* m_pkVertex; NiColorA* m_pkColor; };
struct NiLinesData : NiGeometryData { unsigned char* m_pkFlags; };
struct NiTriShapeData : NiGeometryData {
    unsigned short* m_pusTriList;
    unsigned short* GetTriangleList();
};
struct Target {
    struct { NiGeometryData* m_pObject; } m_spModelData;
    struct { NiPoint3 m_Translate; } m_kLocal;
};
struct NiLines : Target {};
struct NiTriShape : Target {};
struct BSMultiBoundShape : NiObject {
''', debug_slots('Shape'), r'''
    int flags{};
    virtual bool BSMultiBoundSphere_QPointWithin(NiPoint3*);
    virtual void SetGridPosition(const NiPoint3&);
    const NiRTTI* GetRTTI() const;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundAABB : BSMultiBoundShape {
''', debug_slots('AABB'), r'''
    NiPoint3 Center, HalfExtents;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
''', debug_slots('OBB'), r'''
    float axis[3][3]{{1,2,3},{4,5,6},{7,8,9}};
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundSphere : BSMultiBoundShape {
''', debug_slots('Sphere'), r'''
    NiPoint3 Center;
    float Radius=4.5f;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
struct BSMultiBoundCapsule : BSMultiBoundShape {
''', debug_slots('Capsule'), r'''
    NiPoint3 PointA, PointB;
    float Radius=2.5f;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
''', *names, 'NiBound::NiBound() = default;', 'const NiPoint3 NiPoint3::ZERO{};',
        method(source(MAIN + 'niplane.cpp'), 'NiPlane::NiPlane()'),
        method(source(MAIN + 'nitrishapedata.cpp'), 'unsigned short* NiTriShapeData::GetTriangleList()'),
        method(source('src/bsshader/imagespaceeffectparam.h'), 'NiColorA::NiColorA('),
        method(source('src/fallout_shared/bgsprimitive.cpp'), 'int BSMultiBoundAABB::GetDebugGeomShapeSize('),
        method(meta, 'bool BSMultiBoundShape::BSMultiBoundSphere_QPointWithin('),
        method(meta, 'void BSMultiBoundShape::SetGridPosition('),
        method(viewer, 'char* NiViewerStrings_NiGetViewerString_Title('),
        method(viewer, 'char* __cdecl NiGetViewerString_00a7d550('),
        method(obj, 'void AppendViewerString('),
        method(obj, 'void AppendNativeViewerTitle('),
        method(source(MAIN + 'nipoint3.cpp'), 'char* NiPoint3::GetViewerString_00a59af0('),
        method(source(MAIN + 'console/nimatrix3.cpp'), 'char* NiMatrix3::GetViewerString('), r'''
#include "fnv_win32_bound_viewers.inl"
#include "fnv_win32_bound_queries.inl"
#include "fnv_win32_bound_frustum.inl"
#include "fnv_win32_bound_debug.inl"
#include "ni_bound_queries_smoke.inl"
#include <initializer_list>
#include <type_traits>
static_assert(std::is_abstract_v<BSMultiBoundShape>);
void checkSlots(BSMultiBoundShape& shape, int first, int second) {
    assert(shape.vf43() == first && shape.GetDebugGeomShapeSize() == second);
}
void point(NiPoint3& p, float x) { p.x=x; p.y=x+1; p.z=x+2; }
void expect(BSMultiBoundShape& shape, std::initializer_list<const char*> lines, bool baseOnly = false) {
    NiViewerStringsArray a;
    AppendViewerString(a, nullptr); // Leave an empty slot before the first line.
    const int before = shape.calls;
    if (baseOnly)
        shape.BSMultiBoundShape::GetViewerStrings(&a);
    else
        shape.GetViewerStrings(&a);
    assert(shape.calls==before+1 && a.m_pBase[0]==nullptr);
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
    checkBoundQueries();
    checkBoundFrustum();
    checkBoundGeometry();
    BSMultiBoundAABB box;
    assert(box.BSMultiBoundShape::GetRTTI()==&cellShapeType);
    expect(box,{},true);
    checkSlots(box,24,36);
    point(box.Center,1); point(box.HalfExtents,4);
    expect(box,{"--- BSMultiBoundAABB ---","Center = (1,2,3)","Half Extents = (4,5,6)"});
    BSMultiBoundOBB obb;
    checkSlots(obb,24,36);
    point(obb.Center,1); point(obb.HalfExtents,4);
    expect(obb,{"--- BSMultiBoundAABB ---","Center = (1,2,3)","Half Extents = (4,5,6)",
                "--- BSMultiBoundOBB ---","Axis = ((1,2,3),(4,5,6),(7,8,9))"});
    BSMultiBoundSphere sphere;
    checkSlots(sphere,2,3);
    point(sphere.Center,-1);
    expect(sphere,{"--- BSMultiBoundSphere ---","Center = (-1,0,1)","Radius = 4.5"});
    BSMultiBoundCapsule capsule;
    checkSlots(capsule,2,3);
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
