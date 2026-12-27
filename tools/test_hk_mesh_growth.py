"""Win32 growth paths shared by MakeConvex and weldVertices."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_support, is_native_image
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_hk_tracer import ARRAY
from x64_hk_pack import POINTER_MAP
from x64_sources import prepare_selected_tree
from x86_hk_mesh_growth import AGENT, CAPSULE, RADIX32, WELD
from x86_hk_splice import ASSEMBLER, DEBUGGER, INSERT, SKELETON, SPLICE
from x86_hk_geometry_arrays import MESH
from x86_hk_viewer_arrays import BUILDER, JOB, VIEWER
from x86_hk_edge_reserve import EDGES, HULL, KNOTS
from x86_hk_pack_reserve import WRITER, STAGING
from x86_hk_hull_buffers import COMPOUND
from x86_hk_hull_owners import OWNER


def pack_sources():
    writer, stage = map(unit, (WRITER, STAGING))
    return ('namespace PackTest {\n'
            + writer[writer.index('__forceinline hkMemoryRouter& S_GetRouter()'):
                     writer.index('struct S_00db8670_MapBase64')]
            + writer[writer.index('template <class T> struct ArrayBase\n'):
                     writer.index('template <class T> struct LocalArray : ArrayBase')]
            + writer[writer.index('template <class T> __forceinline void ArrayBase<T>::reserve'):
                     writer.index('// Writes global and local fixup data')]
            + stage[stage.index('template <class T>\nstatic __forceinline void Array_reserve('):
                    stage.index('struct Skeleton { int u00,u04,u08; short* parents;')]
            + 'struct Body;\n'
            + function(stage, 'template<class T> struct PointArray {').rstrip() + ';\n}\n'
            + stage[stage.index('template <typename T> inline void ConstructWithCopy(T* p, int n,'):
                    stage.index('// Marks entries referenced by filter->unk0c')]
            + function(stage, '// @fnv 0x00cde5e0'))


def hull_geometry_sources(hull):
    owner = unit(OWNER)
    def section(first, after):
        i = hull.index(first)
        return hull[i:hull.index(after, i)]

    return ('#include "fnv_win32_hk_sections.h"\n#include "fnv_win32_hk_ptr_insert.inl"\n'
            + '#include "fnv_win32_hk_hull_view.h"\n#include "Vec4.h"\n'
            + '#include "fnv_win32_hk_centroid.h"\n'
            + ''.join(line + '\n' for line in owner.splitlines() if 'FnvHavok::HullView::' in line and line.endswith('}'))
            + function(owner, '// @fnv 0x00d752d0')
            + next(l for l in (ROOT / 'tools/x64/fnv_win32_proxy_position.inl').read_text().splitlines()
                   if l.startswith('alignas(16) __m128 DAT_01267e30 =')) + '\n'
            + function(hull, 'extern const double DAT_0104e138 =')
            + function(owner, 'struct PayloadOwner {') + ';\n'
            + function(owner, '// @fnv 0x00d74ed0')
            + function(owner, '// @fnv 0x00d75120')
            + function(owner, '// @fnv 0x00d75200')
            + section('__forceinline LocalM128& Vec4::getQuad()', 'using ::_mm_store_ss;')
            + section('static __forceinline LocalM128 broadcast(float f)', 'using ::_mm_add_ps;')
            + owner[owner.index('#include "fnv_win32_hk_hull_faces.h"'):owner.index('// Releases each queued element')]
            + function(owner, '// @fnv 0x00d752c0')
            + function(unit(POINTER_MAP), '// @fnv 0x00cb1930')
            + function(hull, 'template<class Key> struct HullIndexMap') + ';\n'
            + 'struct IndexVertex;\n'
            + section('struct HullFace {', 'struct HullBool {')
            + 'namespace GeometryTest {\n'
            + section('template <class T> struct HullArrayBase', 'inline void PushEdge(')
            + next(l for l in hull.splitlines() if l.startswith('inline hkMemoryRouter* Holder()')) + '\n'
            + section('inline void PushEdge(', 'inline float Real(')
            + section('template <typename T>\nstruct S_00d76410_ArrayLocalForm', 'using ::_mm_mul_ps;')
            + section('static __forceinline hkVector4& nextOutput', 'template<class Key> struct HullIndexMap')
            + section('struct S_00d76410_Hull {', '__forceinline void S_00d76410_Builder::generatePlanar(')
            + section('struct S_00d77380_ArrayLocalForm', 'struct S_00d77380 {')
            + section('struct S83_PlainElement', 'struct S83_Fmt {')
            + '}\n'
            + section('struct S00d81510_TypeIsPod', '__forceinline bool operator==(const S00d81510_Vertex&'))


def edge_sources():
    edges, knots = map(unit, (EDGES, KNOTS))
    hull = unit(HULL)
    # The viewer has its own unrelated PlaneVector in a different unit.
    return ('typedef ::__m128 LocalM128;\nnamespace HullBase {\n'
            + hull[hull.index('class PlaneScalar {'):hull.index('struct PlaneArgument {')]
            + '}\nnamespace HullTest {\nusing HullBase::PlaneScalar;\n'
            + function(unit(COMPOUND), 'struct D78ea0Arr\n') + ';\n'
            + hull[hull.index('struct BlendArray {'):hull.index('struct BlendSpan {')]
            + hull[hull.index('template<class T> struct ExportArray {'):
                   hull.index('template<class T,int N> struct ExportLocalArray')]
            + hull[hull.index('template<class T> struct PolygonArray {'):
                   hull.index('template<class T, int N> struct PolygonInplaceArray')]
            + hull[hull.index('struct D76250VectorArrayLocalForm {'):hull.index('struct D76250Shape {')]
            + hull[hull.index('struct S00d76120_ArrLocalForm {'):hull.index('struct S00d76120_cls {')]
            + hull[hull.index('class PlaneVector: public ::PlaneVector'):hull.index('struct PlaneMatrix {',
                   hull.index('class PlaneVector: public ::PlaneVector'))].replace('public ::PlaneVector', 'public HullBase::PlaneVector')
            + hull[hull.index('struct PlanePointArray:'):hull.index('struct PlaneHull: ::PlaneHull')]
            + hull[hull.index('struct OffsetArray {'):hull.index('union OffsetWorkspace')]
            + hull[hull.index('struct S00d79ab0_TypeIsPod'):hull.index('struct S00d79ab0_RadialSort')]
            + 'struct S00d82ad0_Vtx;\n'
            + hull[hull.index('struct S00d82ad0_Tri {'):hull.index('struct S00d82ad0_E {')]
            + hull[hull.index('struct S00d82ad0_Edge {'):hull.index('struct S00d82ad0_Less {')]
            + hull[hull.index('struct S00d82ad0_VecArr {'):hull.index('struct S00d82ad0_Stream {')]
            + '}\n' + hull_geometry_sources(hull) + 'struct EdgeNode;\n'
            + edges[edges.index('template <class T> struct EdgeArray'):edges.index('struct PoolPage\n')]
            + knots[knots.index('template<class T> struct KnotArray'):knots.index('// src: HAVOK_LIB 0x00e556f0')])


def viewer_sources():
    builder, job, viewer = map(unit, (BUILDER, JOB, VIEWER))
    return ('struct OutputShape;\n'
            + builder[builder.index('struct OutputArray\n'):builder.index('extern bool* FUN_00ceb8d0')]
            + job[job.index('struct HeapPolicy {'):job.index('template<class T> class StackArray')]
            + 'struct InternalConstraint;\n'
            + job[job.index('struct __declspec(align(8)) ProbeEntry {'):
                  job.index('struct __declspec(align(16)) ProbeCallback')]
            + next(l for l in viewer.splitlines() if l.startswith('void* hkpConvexRadiusViewer_m_tag;'))
            + '\n' + viewer[viewer.rindex('struct VObj\n'):])


def geometry_sources():
    source = unit(MESH)
    capsule = unit(CAPSULE)

    def section(first, after):
        a = source.index(first)
        return source[a:source.index(after, a)]

    return (capsule[capsule.index('template <typename T> struct CapsuleArrayView'):
                    capsule.index('__forceinline hkGeometry::hkGeometry()')]
            + capsule[capsule.index('struct CapsuleVertices\n'):
                      capsule.index('__forceinline void* hkGeometry::operator new')]
            + section('struct FUN_00e25ba0_Slot', 'namespace fnv_00e27450')
            + section('struct FUN_00e22970_Item', 'struct FUN_00e229f0_cls')
            + section('namespace fnv_00e237b0 {', 'namespace fnv_00e23800')
            + section('struct S00e22640_Pair', '__forceinline int delayValue')
            + section('struct S_e1ce10_Pod', '// geometry input'))


def splice_sources():
    impl = unit(SPLICE)
    asm = unit(ASSEMBLER)
    debug = unit(DEBUGGER)
    insert = unit(INSERT)
    mem = unit('src/havok/common/base/memory/util/hkmemutil.cpp')
    return ('#include "hkaSkeleton.h"\n#include "fnv_win32_hk_splice.h"\n'
            + mem[mem.index('void __cdecl CopyMemoryBackward'):mem.index('void __cdecl FUN_00ec61c0')]
            + insert[insert.index('// @fnv 0x00cd1e20'):insert.index('struct SpawnedSub\n')]
            + impl[impl.index('template struct HkSpliceArray<short>'):impl.index('struct FUN_00cdea80_cls')]
            + impl[impl.index('struct CE6Array {'):impl.index('struct CE6Hull {')]
            + asm[asm.index('template <class T> __forceinline void constructCopy('):asm.index('struct P154PairArray')]
            + debug[debug.index('struct ItemCD17'):debug.index('// @fnv 0x00cd1710')]
            + function(debug, '// @fnv 0x00cd1710')
            + function(unit(SKELETON), '// @fnv 0x00cde3d0'))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    s = unit(ARRAY)
    types = (s[s.index('struct __declspec(align(16)) ArrayVectorLocal_00c70de0'):s.index('int __cdecl CreateFromSource(')]
             + s[s.index('struct S00c70de0_ArrayLocalForm'):s.index('// Builds 18 vertices')]
             + s[s.index('#include "fnv_win32_hk_weld.h"'):])
    records = unit(RADIX32)
    types += unit(WELD) + function(records, '// @fnv 0x00db0060')
    types += records[records.index('struct RadixRecord'):records.index('// Sorts RadixRecord')]
    types += function(records, '// @fnv 0x00da0010')
    types += records[records.index('template <class T> __forceinline T* hkMemoryAllocator::_bufAlloc'):
                     records.index('struct MaskArg')]
    agent = unit(AGENT)
    vertex = unit('src/havok/common/scenedata/mesh/hkxvertexbuffer.cpp')
    reader = unit('src/havok/common/serialize/tagfile/binary/hkbinarytagfilereader.cpp')
    types += ('hkMemoryRouter* getTagRouter();\n'
              + reader[reader.index('template <class T> struct TagArray\n'):
                       reader.index('template <class T> struct TagLocalArray')])
    types += vertex[vertex.index('template <typename T> __forceinline void hkArrayBase<T>::GrowArrayCapacity'):
                    vertex.index('__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get')]
    types += ('struct AgentS; struct CollisionAgent;\n'
              + agent[agent.index('struct CollisionAgentMapRecord\n'):agent.index('struct RefObjS\n')]
              + agent[agent.index('__forceinline hkMemoryRouter* getRouter()'):agent.index('class ShapeCollectionAgentA\n')])
    with TemporaryDirectory(prefix='hk-mesh-growth-') as folder:
        tmp = Path(folder)
        (tmp / 'arrays.inl').write_text(types + splice_sources() + geometry_sources() + viewer_sources()
                                       + edge_sources() + pack_sources(),
                                       encoding='latin1')
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = tmp / 'sources'
            prepare_selected_tree(ROOT, src, [], 'x86')
        objects = [compile_allocator(cl, env, tmp, src), compile_global_new(cl, env, tmp, src)]
        for name in ('fnv_native_oei_io', 'fnv_native_havok_memory', 'fnv_native_havok_monitor'):
            objects.append(compile_support(cl, env, tmp, name, (src / 'include',),
                                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/O2')))
        for opt in ('Od', 'O2'):
            image = tmp / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt, '/I' + folder,
                            '/I' + str(src / 'include'), '/I' + str(ROOT / 'tools/x64'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_mesh_growth_smoke.cpp'), '/Fe:' + str(image), *objects],
                           cwd=tmp, env=env, check=True)
            assert is_native_image(image, 'x86')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=15)
            release_image(image)
            print('Win32 /' + opt, 'mesh, agents, vertex/tag growth, splices and skeleton walk passed')


if __name__ == '__main__':
    main()
