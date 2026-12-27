"""Reconnect the Win32 geometry-processing arrays, preserving their own types."""
from x86_doors import block, edit

MESH = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'


def port_geometry_arrays(s):
    # E2299B: 48-byte items. E2266B: 8-byte pairs. Both get the allocator
    # as a parameter; neither is free to pick a different heap.
    s = edit(s, 'void __cdecl hkArrayUtil__reserve(void* mem, FUN_00e22970_Cls* array, int numElem, int sizeElem);',
             'static_assert(sizeof(FUN_00e22970_Item) == 48 && sizeof(FUN_00e22970_Cls) == 12);')
    s = edit(s, 'hkArrayUtil__reserve(apArg1, this, newCap, 0x30);',
             'hkArrayUtil::_reserve(*static_cast<hkMemoryAllocator*>(apArg1), this, newCap, sizeof(FUN_00e22970_Item));')
    a = s.index('struct S00e22640_hkArrayLocalForm')
    b = s.index('struct S00e22640_Arr', a)
    pair = edit(s[a:b], 'hkArrayUtil__reserve(alloc, this,', 'hkArrayUtil::_reserve(*static_cast<hkMemoryAllocator*>(alloc), this,')
    s = s[:a] + pair + 'static_assert(sizeof(S00e22640_Pair) == 8);\n' + s[b:]

    # E14D10: the edge list has its own 8-byte storage, not a 48-byte item.
    a = s.index('struct NakedArray\n')
    b = s.index('\n};', a)
    edges = edit(s[a:b], 'Allocator& heap', 'hkMemoryAllocator& heap', 4)
    edges = edit(edges, 'hkArrayUtil__reserve(&heap, (FUN_00e22970_Cls*)this,', 'hkArrayUtil::_reserve(heap, this,')
    edges = edit(edges, 'ResizeAudioStream(&heap,', 'hkArrayUtil::_reserveMore(heap,')
    edges = edit(edges, 'heap.freeBlock(', 'heap.bufFree(')
    b2 = s.index('\n}', s.index('// @fnv 0x00e14d10', b))
    s = s[:a] + 'static_assert(sizeof(NakedEdgeRef) == 8);\n' + edit(edges + s[b:b2],
        'meshHeap(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().heap()', 3) + s[b2:]

    # E1CE10: both the nested edge buckets and the pointer map.
    a = s.index('template <class T> struct S_e1ce10_ArrayLocalForm')
    b = s.index('// geometry input', a)
    arrays = edit(s[a:b], 'Allocator& alloc', 'hkMemoryAllocator& alloc', 6)
    arrays = edit(arrays, 'meshHeap(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().heap()', 5)
    arrays = edit(arrays, 'alloc.freeBlock(', 'alloc.bufFree(')
    arrays = edit(arrays, 'hkArrayUtil__reserve(&alloc,', 'hkArrayUtil::_reserve(alloc,')
    arrays = edit(arrays, 'ResizeAudioStream(&alloc,', 'hkArrayUtil::_reserveMore(alloc,', 2)
    s = s[:a] + arrays + s[b:]
    b = s.index('\n};', s.index('struct S_e1ce10_Edge {')) + 3
    s = s[:b] + '\nstatic_assert(sizeof(S_e1ce10_Edge) == 20 && sizeof(S_e1ce10_ArrayLocalForm<S_e1ce10_Edge>) == 12);\n' + s[b:]

    # E2116A/E21233/E213CD: header, index and vector. E212CD/E2187E:
    # edge and edge pointer. The weld unit has a different MeshArray.
    a = s.index('template<class T> struct MeshArray {')
    b = s.index('struct ReferenceBase', a)
    arrays = edit(s[a:b], 'Allocator& heap', 'hkMemoryAllocator& heap', 4)
    arrays = edit(arrays, 'meshHeap(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().heap()', 5)
    arrays = edit(arrays, 'heap.freeBlock(', 'heap.bufFree(')
    arrays = edit(arrays, 'hkArrayUtil__reserve(heap,', 'hkArrayUtil::_reserve(heap,')
    arrays = edit(arrays, 'ResizeAudioStream(heap,', 'hkArrayUtil::_reserveMore(heap,', 2)
    s = s[:a] + arrays + 'static_assert(sizeof(MeshEdge) == 8 && sizeof(MeshVec) == 16);\n' + s[b:]

    # E25BA0 allocates the table itself as a block; only the slot array
    # and individual slot buffers are variable-size buffers.
    s = block(s, 'struct MemAllocator {', 'struct FUN_00e25ba0_Slot {', '')
    s = block(s, 'extern "C" void __cdecl hkArrayUtil__reserve(MemAllocator*', 'struct FUN_00e25ba0_cls {',
              'static_assert(sizeof(FUN_00e25ba0_Slot) == 12 && sizeof(FUN_00e25ba0_Table) == 16);\n')
    s = block(s, '    hkMemoryRouter* audio1 =', '    if (t != 0) {',
              '    static_assert(offsetof(FUN_00e25ba0_cls, m_pTable) == 0x24c);\n'
              '    auto* t = static_cast<FUN_00e25ba0_Table*>(hkMemoryRouter::getInstance().heap().blockAlloc(0x10));\n')
    s = block(s, '    hkMemoryRouter* audio2 =', '    int cap = t->m_cap',
              '    hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();\n')
    s = edit(s, 'hkArrayUtil__reserve(alloc, t, cap, 0xc);', 'hkArrayUtil::_reserve(alloc, t, cap, 0xc);')
    s = block(s, '            hkMemoryRouter* audio3 =', '            w[-1] = 0;',
              '            hkMemoryAllocator& a3 = hkMemoryRouter::getInstance().heap();\n')
    s = edit(s, 'a3->Free((void*)w[-2],', 'a3.bufFree((void*)w[-2],')

    a = s.index('namespace fnv_00e237b0 {')
    b = s.index('}  // namespace fnv_00e237b0', a)
    leaf = block(s[a:b], 'extern "C" hkMemoryRouter*', 'struct FUN_00e237b0_Owner',
                 'static_assert(offsetof(FUN_00e237b0_Input, entry) == 0x20);\n')
    leaf = edit(leaf, 'hkMemoryRouter* alloc = hkMemoryRouter_getInstance();',
                'hkMemoryRouter& router = hkMemoryRouter::getInstance();')
    leaf = edit(leaf, 'ResizeAudioStream(static_cast<void*>(alloc->m_heap), values, 4);',
                'hkArrayUtil::_reserveMore(router.heap(), values, 4);')
    return s[:a] + leaf + s[b:]
