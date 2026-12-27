"""Win32 heap-backed concave mesh edge and NURBS knot arrays."""

from x86_doors import block, edit

EDGES = 'src/staging/blk_00e00000_od_o2_nood_variant.cpp'
KNOTS = 'src/staging/blk_00e40000_o2_rtm_variant.cpp'
HULL = 'src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull_gs_ehsc_nogs_noehsc_variant.cpp'


def port_hull(s):
    # D7882E/D789A3 reserve exact plane counts. Both second-path appends
    # are inlined, whereas the first uses OffsetArray::AddBack.
    s = edit(s, 'void __cdecl hkArrayUtil__reserve(void*,void*,int,int);',
             'static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10 && sizeof(LocalM128) == 16);')
    s = edit(s, 'S_00d7a010_Router& router=S_00d7a010_Router::hkMemoryRouter_getInstance();',
             'hkMemoryRouter& router=hkMemoryRouter::getInstance();', 4)
    s = edit(s, 'hkArrayUtil__reserve(router.m_pStreamAllocator,this,n,16);',
             'hkArrayUtil::_reserve(router.heap(),this,n,16);')
    s = edit(s, 'ResizeAudioStream(router.m_pStreamAllocator,', 'hkArrayUtil::_reserveMore(router.heap(),', 3)
    s = edit(s, 'S_00d7a010_Alloc& a=S_00d7a010_Router::hkMemoryRouter_getInstance().heap();',
             'hkMemoryAllocator& a=hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'a.ReturnMemory(data,(capacity&0x3fffffff)*16);', 'a.bufFree(data,(capacity&0x3fffffff)*16);')

    # Voronoi cell scratch arrays hold vectors, but the output is hull
    # pointers. D79B64/D79B8E reserve 16-byte items; D79EFC grows by 4.
    start = s.index('struct S00d79ab0_ArrayUtil {')
    end = s.index('struct S00d79ab0_RadialSort {', start)
    part = edit(s[start:end], 'S_00d7a010_Alloc&', 'hkMemoryAllocator&', 7)
    part = edit(part, 'S_00d7a010_Router::hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstance()')
    part = edit(part, 'hkArrayUtil__reserve(&a,', 'hkArrayUtil::_reserve(a,')
    part = edit(part, 'ResizeAudioStream(&a,', 'hkArrayUtil::_reserveMore(a,')
    part = edit(part, 'a.ReturnMemory(', 'a.bufFree(')
    s = s[:start] + part + s[end:]

    # D82BDE/D83256 double capacity on expand; D82C34 reserves exactly
    # the requested number of 12-byte edges. D82FBE appends when full.
    s = edit(s, 'void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);',
             'static_assert(sizeof(S00d82ad0_Edge) == 12 && sizeof(S00d79ab0_Vector4) == 16);')
    s = block(s, 'struct S00d82ad0_Alloc {', 'struct S00d82ad0_VecArr {', '')
    s = edit(s, 'S00d82ad0_Alloc& a = S00d82ad0_router()->heap();',
             'hkMemoryAllocator& a = hkMemoryRouter::getInstance().heap();', 3)
    s = edit(s, 'a.ReturnMemory(m_data, (m_capFlags', 'a.bufFree(m_data, (m_capFlags', 2)
    s = edit(s, 'hkArrayUtil__reserve(&a, this, newSize < c2 ?', 'hkArrayUtil::_reserve(a, this, newSize < c2 ?')
    s = edit(s, 'S00d82ad0_Router* r = S00d82ad0_router();', 'hkMemoryRouter& r = hkMemoryRouter::getInstance();', 2)
    s = edit(s, 'hkArrayUtil__reserve(r->m_pStreamAllocator, this, n, sizeof(S00d82ad0_Edge))',
             'hkArrayUtil::_reserve(r.heap(), this, n, sizeof(S00d82ad0_Edge))')
    s = edit(s, 'ResizeAudioStream(r->m_pStreamAllocator, this, sizeof(S00d82ad0_Edge))',
             'hkArrayUtil::_reserveMore(r.heap(), this, sizeof(S00d82ad0_Edge))')
    return '#include "hkArray.h"\n' + s


def port_edges(s):
    s = '#include "hkMemoryRouter.h"\n#include "hkArray.h"\n' + s
    s = edit(s, 'struct EdgeAllocator;', '''static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
static_assert(offsetof(EdgeMesh, count) == 0x30);
static_assert(sizeof(EdgeRef) == 8 && sizeof(float) == 4);''')
    s = block(s, '    void grow(int elementSize);\n};\nstruct EdgeAllocator\n',
              'float Hkgpmesh_ComputeValues_00e13870(', '''    void reserve(int needed);
    void grow();
    void clear();
};
''')
    # E19621/E19655: three entries per face; double if that gives more room.
    # E19712/E19757: only grow on a full array. Release only owned buffers.
    s = block(s, 'template <class T> inline void EdgeAllocator::reserve(', 'struct PoolPage\n', '''
template <class T> inline void EdgeArray<T>::reserve(int needed)
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    const int available = getCapacity();
    if (available < needed)
        hkArrayUtil::_reserve(heap, this, needed < available * 2 ? available * 2 : needed, sizeof(T));
}
template <class T> inline void EdgeArray<T>::grow()
{
    hkMemoryRouter& router = hkMemoryRouter::getInstance();
    if (size == getCapacity())
        hkArrayUtil::_reserveMore(router.heap(), this, sizeof(T));
}
template <class T> inline void EdgeArray<T>::clear()
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    size = 0;
    if ((capacity & 0x80000000) == 0)
        heap.bufFree(data, getCapacity() * sizeof(T));
    data = 0;
    capacity = 0x80000000;
}
''')
    s = edit(s, '        EdgeMemory* memory = hkMemoryRouter_getInstance();\n', '', 4)
    for name, stride in (('refs', 8), ('scores', 4)):
        s = edit(s, f'memory->allocator->reserve({name}, required, {stride});', f'{name}.reserve(required);')
        s = edit(s, f'{name}.grow({stride});', f'{name}.grow();')
        s = edit(s, f'memory->allocator->clear({name}, {stride});', f'{name}.clear();')
    return s + '\nstatic_assert(sizeof(EdgeArray<EdgeRef>) == 12 && offsetof(EdgeArray<float>, capacity) == 8);\n'


def port_knots(s):
    # E55C62/E55CD3: only the two RemoveCurveKnot arrays, not the unrelated
    # allocator overloads and stack scratch storage elsewhere in this unit.
    s = edit(s, 'void hkArrayUtil__reserve(void*,void*,int,int);',
             '''static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
static_assert(sizeof(RemovalVector) == 16 && sizeof(float) == 4);''')
    s = edit(s, '        HolderStub* h = hkMemoryRouter_getInstance();\n        void* alloc = h->m_pAllocator;',
             '        hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'hkArrayUtil__reserve(alloc, this, num < doubled ? doubled : num, sizeof(T));',
             'hkArrayUtil::_reserve(alloc, this, num < doubled ? doubled : num, sizeof(T));')
    return s + '\nstatic_assert(sizeof(KnotArray<RemovalVector>) == 12 && offsetof(KnotArray<float>, capacity) == 8);\n'


def port_edge_reserve(s, path):
    if path == HULL:
        return port_hull(s)
    if path == EDGES:
        return port_edges(s)
    if path == KNOTS:
        return port_knots(s)
    return s
