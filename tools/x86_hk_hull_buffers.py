"""Win32 convex-hull work buffers and compound geometry ownership."""
from x86_doors import block, edit
from x86_hk_edge_reserve import HULL

COMPOUND = HULL.replace('_gs_ehsc_nogs_noehsc_variant', '_decl_variant')


def compound(s):
    # D78F53: the compound array uses the heap, as does the 20-byte hull.
    s = block(s, 'struct D76250Allocator;', 'typedef hkArray<hkVector4> D76250VectorArray;', '')
    s = block(s, 'struct D76250Allocator\n', 'struct D78ea0Arr\n', '')
    s = edit(s, 'D76250Allocator&', 'hkMemoryAllocator&', 2)
    s = edit(s, 'fnvc_adapt::hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstance()', 3)
    s = edit(s, 'allocator.ReturnMemory(m_data,', 'allocator.bufFree(m_data,')
    s = edit(s, '.heap().AllocateMemoryBlock(bytes)', '.heap().blockAlloc(bytes)')
    s = edit(s, 'hkArrayUtil__reserve(&alloc, &arr, newcap, 16);', 'hkArrayUtil::_reserve(alloc, &arr, newcap, 16);')
    return ('#include "hkMemoryRouter.h"\n' + s
            + '\nstatic_assert(offsetof(hkMemoryRouter, m_heap) == 0x10 && sizeof(D78ea0Arr) == 12);\n')


def blend(s):
    # D78CEA/D78DA4/D78E63: scratch is +0C, but D78E02 uses +10.
    s = block(s, 'struct BlendFactory {', 'struct BlendInput {',
              'static_assert(offsetof(hkMemoryRouter, m_temp) == 0x0c && sizeof(BlendObject) == 20);\n')
    s = edit(s, 'BlendRouter* h=router();', 'hkMemoryRouter& h=hkMemoryRouter::getInstance();', 2)
    s = edit(s, 'ResizeAudioStream((void*)h->heap,this,16);', 'hkArrayUtil::_reserveMore(h.temp(),this,16);')
    s = edit(s, 'clearAndFree(BlendHeap& heap)', 'clearAndFree(hkMemoryAllocator& temp)')
    s = edit(s, 'heap.ReturnMemory(data,(capacity&0x3fffffff)*16);', 'temp.bufFree(data,(capacity&0x3fffffff)*16);')
    s = edit(s, 'clearAndFree(*router()->heap);', 'clearAndFree(hkMemoryRouter::getInstance().temp());')
    s = edit(s, 'hkArrayUtil__reserve((D76250Allocator*)h->heap,&out,total,16);',
             'hkArrayUtil::_reserve(h.temp(),&out,total,16);')
    return edit(s, 'h=router();\n    BlendObject* obj=(BlendObject*)h->factory->alloc(20);',
                'BlendObject* obj=(BlendObject*)hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(BlendObject));')


def vectors(s):
    # D76120, D774A0, D77840, D7C610, D7CF00, D827B0: vectors from
    # the heap. Other overloads (including D77380) remain distinct.
    s = block(s, 'struct D76250Allocator;', 'struct D76250VectorArrayLocalForm {', '')
    s = edit(s, 'struct D76250Allocator : S_00d7a010_Alloc {};', '')
    s = edit(s, 'D76250Allocator&', 'hkMemoryAllocator&', 21)
    s = edit(s, 'D76250MemoryRouter& router', 'hkMemoryRouter& router', 3)
    s = edit(s, 'fnvc_adapt::hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstance()', 27)
    s = edit(s, '*(D76250Allocator*)hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()')
    start = s.index('struct S_00d77380_ArrayLocalForm')
    s = edit(s[:start], 'hkArrayUtil__reserve(&alloc, this, newSize, sizeof(hkVector4));',
             'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(hkVector4));', 2) + s[start:]
    s = edit(s, 'hkArrayUtil__reserve(&alloc, this, want,', 'hkArrayUtil::_reserve(alloc, this, want,')
    s = edit(s, 'hkArrayUtil__reserve(&alloc, &arr, newSize,', 'hkArrayUtil::_reserve(alloc, &arr, newSize,')
    s = edit(s, 'S_00d7a010_Alloc& heap = (S_00d7a010_Alloc&)hkMemoryRouter::getInstance().heap();',
             'hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'heap.ReturnMemory(arr.m_data,', 'heap.bufFree(arr.m_data,')
    s = edit(s, 'S_00d7a010_Alloc& heap=S_00d7a010_Router::hkMemoryRouter_getInstance().heap();',
             'hkMemoryAllocator& heap=hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'heap.ReturnMemory(m_data,getCapacity()*sizeof(PlaneVector))',
             'heap.bufFree(m_data,getCapacity()*sizeof(PlaneVector))')
    s = edit(s, 'ResizeAudioStream((void*)&heap,this,sizeof(PlaneVector))',
             'hkArrayUtil::_reserveMore(heap,this,sizeof(PlaneVector))')
    s = edit(s, 'ResizeAudioStream((void*)&alloc,&out,16)', 'hkArrayUtil::_reserveMore(alloc,&out,16)')
    s = edit(s, 'ResizeAudioStream(&a2, &out, 0x10)', 'hkArrayUtil::_reserveMore(a2, &out, 0x10)')
    s = edit(s, 'S_00d7a010_Alloc& al = *(S_00d7a010_Alloc*)&a3;\n        al.ReturnMemory(',
             'a3.bufFree(')
    s = edit(s, 'ProjectionAllocator& a=(ProjectionAllocator&)', 'hkMemoryAllocator& a=')
    s = edit(s, 'a.ReturnMemory(m_data,getCapacity()*sizeof(hkVector4))',
             'a.bufFree(m_data,getCapacity()*sizeof(hkVector4))')
    s = block(s, 'struct S00d7cf00_FreeAllocator {', 'class S00d7cf00_ArrayLocalForm {', '')
    s = edit(s, '(S00d7cf00_FreeAllocator&)alloc()', 'alloc()')
    s = edit(s, 'S00d7cf00_FreeAllocator& a', 'hkMemoryAllocator& a')
    s = edit(s, 'a._bufFree(m_data, getCapacity());', 'a.bufFree(m_data, getCapacity() * sizeof(hkVector4));')
    return edit(s, 'hkArrayUtil__reserve(&a, this, newSize, sizeof(hkVector4));',
                'hkArrayUtil::_reserve(a, this, newSize, sizeof(hkVector4));')


def output_arrays(s):
    # D7DF60 polygon indices/pointers, D7E740 export bytes, shorts and
    # pointers, D83430 expansion vectors. D77BE0 clips 16-byte vertices.
    s = edit(s, 'ExportAllocator& a=(ExportAllocator&)', 'hkMemoryAllocator& a=')
    s = edit(s, 'ExpandHeap& heap=(ExpandHeap&)', 'hkMemoryAllocator& heap=')
    s = edit(s, 'a.ReturnMemory(data,', 'a.bufFree(data,', 2)
    s = edit(s, 'heap.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(ExpandVector))',
             'heap.bufFree(data,(capacity&0x3fffffff)*sizeof(ExpandVector))')
    s = edit(s, 'hkArrayUtil__reserve(&a,this,newcap,', 'hkArrayUtil::_reserve(a,this,newcap,')
    s = edit(s, 'hkArrayUtil__reserve(&a, this, newSize, sizeof(T))', 'hkArrayUtil::_reserve(a, this, newSize, sizeof(T))')
    s = edit(s, 'hkArrayUtil__reserve(&heap,this,newSize,', 'hkArrayUtil::_reserve(heap,this,newSize,')
    s = edit(s, 'ResizeAudioStream((void*)&router.heap(),', 'hkArrayUtil::_reserveMore(router.heap(),', 3)
    s = edit(s, 'ResizeAudioStream((void*)&a,this,sizeof(T))', 'hkArrayUtil::_reserveMore(a,this,sizeof(T))')
    s = edit(s, 'HullMemory* pMem = ((HullMemory*)&hkMemoryRouter::getInstance());',
             'hkMemoryRouter& router = hkMemoryRouter::getInstance();', 3)
    s = edit(s, 'HullAllocator* pAlloc = pMem->m_pAllocator;', 'hkMemoryAllocator& alloc = router.heap();', 2)
    s = edit(s, 'pAlloc->BufFree(m_pData,', 'alloc.bufFree(m_pData,')
    s = edit(s, 'hkArrayUtil__reserve((D76250Allocator*)pAlloc,', 'hkArrayUtil::_reserve(alloc,')
    s = edit(s, 'ResizeAudioStream((D76250Allocator*)pMem->m_pAllocator,', 'hkArrayUtil::_reserveMore(router.heap(),')
    return edit(s, 'HullMemory* mem = (HullMemory*)&hkMemoryRouter::getInstance();\n'
                '        FUN_00d76ca0* p = (FUN_00d76ca0*)mem->m_pAllocator->BlockAlloc(n);',
                'FUN_00d76ca0* p = (FUN_00d76ca0*)hkMemoryRouter::getInstance().heap().blockAlloc(n);')


def port_hull_buffers(s, path):
    if path == COMPOUND:
        return compound(s)
    if path == HULL:
        return output_arrays(vectors(blend(s)))
    return s
