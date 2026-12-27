"""Win32 convex hull geometry, split scratch and output array allocators."""
from x86_doors import block, edit
from x86_hk_edge_reserve import HULL


def geometry(s):
    # D76410 geometry, not the adjacent vertex map's private interface.
    s = edit(s, 'void __cdecl hkArrayUtil__reserve(S_00d76410_Alloc* mem, void* array, int numElem, int sizeElem);', '')
    s = edit(s, 'S_00d76410_Alloc& alloc, int n)', 'hkMemoryAllocator& alloc, int n)', 2)
    for method in ('GrowArrayCapacity', '_expandBy'):
        s = edit(s, method + '(getRouter().heap(), n)', method + '(hkMemoryRouter::getInstance().heap(), n)')
    s = edit(s, 'S_00d76410_Alloc& alloc = getRouter().heap();',
             'hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'alloc.ReturnMemory(indices.m_data,', 'alloc.bufFree(indices.m_data,')
    # D773F3 and D7748E: planes are 16-byte items; slot +10h is bufFree.
    s = block(s, 'struct S_00d77380_Allocator {', '__forceinline void hkVector4::set(float x, float y, float z, float w)',
              'static_assert(sizeof(S_00d76410_Tri) == 16 && sizeof(S_00d76410_Geometry) == 24);\n')
    s = edit(s, 'S_00d77380_Allocator& alloc = fnvc_adapt2::hkMemoryRouter_getInstance().heap();',
             'hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();', 2)
    s = edit(s, 'alloc.ReleaseBlock(m_data, getCapacity() * sizeof(hkVector4));',
             'alloc.bufFree(m_data, getCapacity() * sizeof(hkVector4));')
    return edit(s, 'hkArrayUtil__reserve(&alloc, this, newSize, sizeof(hkVector4));',
                'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(hkVector4));')


def hull_builder(s):
    # D7D345/D7D4C4 and D7D78A..D7D98B: temporary areas, planes and
    # edge stack. D7D73C/D7DAE4/D7DD72/D7DDFA grow the persistent planes.
    s = edit(s, 'inline hkMemoryRouter* Holder() { return (hkMemoryRouter*)hkMemoryRouter_getInstance(); }',
             'inline hkMemoryRouter* Holder() { return &hkMemoryRouter::getInstance(); }')
    s = edit(s, 'hkArrayUtil__reserve(((HullAllocator*)h->m_temp), &areas, numFaces, 8);',
             'hkArrayUtil::_reserve(h->temp(), &areas, numFaces, 8);')
    s = edit(s, 'HullAllocator* heap = ((HullAllocator*)hh->m_temp);',
             'hkMemoryAllocator& temp = hh->temp();', 4)
    s = edit(s, 'hkArrayUtil__reserve(heap, &facePlanes, newCap, 0x10);',
             'hkArrayUtil::_reserve(temp, &facePlanes, newCap, 0x10);')
    s = edit(s, 'heap->BufFree(', 'temp.bufFree(', 3)
    s = edit(s, 'ResizeAudioStream((void*)((HullAllocator*)h->m_temp), (void*)&a, 8);',
             'hkArrayUtil::_reserveMore(h->temp(), &a, sizeof(IndexEdge));')
    s = edit(s, 'ResizeAudioStream((void*)((HullAllocator*)h->m_heap), (void*)',
             'hkArrayUtil::_reserveMore(h->heap(), ', 2)
    s = edit(s, 'S_00d7c340_Router* r=hkMemoryRouter_getInstance();',
             'hkMemoryRouter& r=hkMemoryRouter::getInstance();')
    s = edit(s, 'ResizeAudioStream(r->unk10,this,16);', 'hkArrayUtil::_reserveMore(r.heap(),this,16);')
    return edit(s, 'struct BevelHull {', 'static_assert(sizeof(IndexEdge) == 8 && sizeof(BevelVector) == 16);\nstruct BevelHull {')


def split_arrays(s):
    # D81575 uses 16-byte elements, D81976/D8214A/D82379 use 64.
    # Keep the original POD vs class construction/destruction split.
    # Placement construction does not own the array storage. Use the CRT
    # placement pair rather than a vertex-specific unpaired operator new.
    s = edit(s, 'inline void* operator new(size_t, void* p) { return p; }', '')
    s = edit(s, '__forceinline void* operator new(size_t, S00d81510_Vertex* p) throw() { return p; }', '')
    s = '#include <new>\n' + s
    # D81996/D8216E/D82397 test each destination before the stores.
    s = edit(s, '::new (t + i) T;',
             'T* slot = i ? t + i : t;\n        if (slot) ::new (slot) T;')
    s = block(s, 'struct S00d81510_Allocator {', 'template <typename T> __forceinline void S00d81510_construct', '')
    s = edit(s, 'S00d81510_Allocator&', 'hkMemoryAllocator&', 4)
    s = edit(s, 'reinterpret_cast<S00d81510_Router&>(*hkMemoryRouter_getInstance()).heap()',
             'hkMemoryRouter::getInstance().heap()')
    start = s.index('struct S00d81510_TypeIsPod')
    end = s.index('struct S00d81510_VertexList', start)
    part = edit(s[start:end], 'alloc._bufFree<T>(m_data, getCapacity());',
                'alloc.bufFree(m_data, getCapacity() * sizeof(T));')
    s = s[:start] + part + '''static_assert(sizeof(S00d81510_Vertex) == 64);
static_assert(offsetof(S00d81510_Vertex, m_2c) == 0x2c);
static_assert(offsetof(S00d81510_Vertex, m_uiEdgeIndex) == 0x34);
''' + s[end:]
    s = edit(s, 'hkArrayUtil__reserve(&alloc, this, newSize, sizeof(T));',
             'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));', 2)
    s = block(s, 'struct S83_Alloc {', 'struct S83_PlainElement', '')
    s = block(s, 'struct S83_HeapAccess {', 'template <class T> struct S83_ArrayBaseLocalForm', '''
struct S83_HeapAccess {
    __forceinline hkMemoryAllocator& get(const void*) { return hkMemoryRouter::getInstance().heap(); }
};
''')
    s = edit(s, 'S83_Alloc& heap', 'hkMemoryAllocator& heap', 5)
    s = edit(s, 'hkArrayUtil__reserve(heap,this,', 'hkArrayUtil::_reserve(heap,this,')
    s = edit(s, 'ResizeAudioStream(heap,this,sizeof(T))', 'hkArrayUtil::_reserveMore(heap,this,sizeof(T))')
    return edit(s, 'heap.freeElements<T>(m_data,getCapacity());', 'heap.bufFree(m_data,getCapacity()*sizeof(T));')


def hull_maps(s):
    # D76410 and D7D2A0 both reserve(0), then reserve(count), insert
    # pointer->index and query with -1 on misses. CB1A90 owns cleanup;
    # the subsequent A29680 is just a return, not a second release.
    s = block(s, 'struct S_00d76410_Alloc {', 'template <typename T>\nstruct S_00d76410_ArrayLocalForm', '')
    s = block(s, 'struct S_00d76410_Map {', 'struct S_00d76410_Hull {', '''
template<class Key> struct HullIndexMap {
    FUN_00cb18f0_t map{0, 0, -1};
    HullIndexMap() { reserve(0); }
    int GetLogicalSize() const { return map.m_iValueAfterStandIn & 0x7fffffff; }
    void reserve(int n) { map.reservePairs(hkMemoryRouter::getInstance().heap(), n); }
    void insert(Key* key, int value) {
        map.insert(hkMemoryRouter::getInstance().heap(), reinterpret_cast<int>(key), value);
    }
    int lookup(Key* key) const {
        FUN_00cb1930_t view{reinterpret_cast<int*>(map.m_uiStandInValue),
                           map.m_iValueAfterStandIn, map.m_iPairCount};
        return view.LookupHashEntry(reinterpret_cast<int>(key), -1);
    }
    void release() { map.release(hkMemoryRouter::getInstance().heap()); }
};
static_assert(sizeof(HullIndexMap<S_00d76410_Vertex>) == 12);
''')
    s = edit(s, 'S_00d76410_Map map;', 'HullIndexMap<S_00d76410_Vertex> map;')
    s = edit(s, 'map.reserve(0);', '')
    for i, field in enumerate(('m_kPointA', 'm_kPointB', 'm_iThirdValue')):
        s = edit(s, f'map.writeIndex(t->m_vertex{i},tri->{field});', f'tri->{field} = map.lookup(t->m_vertex{i});')
    s = edit(s, 'map.clear();', 'map.release();')
    s = block(s, 'struct FacePtrMap {', 'inline void PushEdge(', '')
    s = edit(s, 'FacePtrMap map;', 'HullIndexMap<HullFace> map;')
    s = edit(s, 'map.Reserve(m_numFaces);', 'map.reserve(m_numFaces);')
    s = edit(s, 'map.Insert(f, idx);', 'map.insert(f, idx);')
    for var in ('f', 'nf'):
        s = edit(s, f'map.LookupHashEntry({var}, -1)', f'map.lookup({var})')
    s = edit(s, 'map.ProcessArgument(((HullAllocator*)Holder()->m_heap));\n    map.Object_DoNothing();',
             'map.release();')
    s = edit(s, 'void __cdecl hkArrayUtil__reduce(HullAllocator* mem, void* arr, int sizeElem, int inplaceMem, int n);', '')
    s = edit(s, 'hkArrayUtil__reduce(((HullAllocator*)h->m_heap), pl, 0x10, 0, pl->m_iElementCount);',
             'fnv_00c909d0::hkArrayUtil__reduce(h->heap(), pl, 0x10, nullptr, pl->m_iElementCount);')
    return ('#include "fnv_win32_hk_ptr_lookup.h"\n#include "fnv_win32_hk_sections.h"\n'
            '#include "fnv_win32_hk_agent_track.h"\n' + s)


def port_hull_geometry(s, path):
    if path != HULL:
        return s
    return hull_maps(split_arrays(hull_builder(geometry(s))))
