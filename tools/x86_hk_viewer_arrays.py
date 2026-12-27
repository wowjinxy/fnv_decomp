"""Win32 Havok job, convex shape builder and viewer array ownership."""
from x86_doors import block, edit

COLLIDE = 'src/havok/physics/utilities/visualdebugger/viewer/collide/'
VIEWER = COLLIDE + 'hkpconvexradiusviewer.cpp'
BUILDER = COLLIDE + 'hkpconvexradiusbuilder_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
JOB = 'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpuintegratejob.cpp'
HEADERS = ('#include "hkMemoryRouter.h"\n#include "hkArray.h"\n'
           'static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);\n')


def port_job(s):
    # D951CE/D95211 reserve 8-byte probes using the temp allocator.
    # Stack and map storage have their own ownership; do not retype them.
    s = edit(s, '__declspec(nothrow) void hkArrayUtil__reserve(void*,void*,int,int);', '')
    s = block(s, 'struct HeapPolicy {', 'template<class T> struct SmallList', '''
struct HeapPolicy { static hkMemoryAllocator& get(const void*) { return hkMemoryRouter::getInstance().heap(); } };
struct TempPolicy { static hkMemoryAllocator& get(const void*) { return hkMemoryRouter::getInstance().temp(); } };
''')
    s = edit(s, 'void reserveWith(TaskAllocator& alloc,int n)', 'void reserveWith(hkMemoryAllocator& alloc,int n)')
    s = edit(s, 'hkArrayUtil__reserve(&alloc,this,grown,sizeof(T))', 'hkArrayUtil::_reserve(alloc,this,grown,sizeof(T))')
    s = edit(s, 'void releaseWith(TaskAllocator& alloc)', 'void releaseWith(hkMemoryAllocator& alloc)')
    s = edit(s, 'alloc.freeElements<T>(data,capacity&0x3fffffff);', 'alloc.bufFree(data,(capacity&0x3fffffff)*sizeof(T));')
    marker = 'struct __declspec(align(16)) ProbeCallback : ProbeEntry'
    return HEADERS + 'static_assert(offsetof(hkMemoryRouter, m_temp) == 0xc);\n' + edit(s, marker, 'static_assert(sizeof(ProbeEntry) == 8);\n' + marker)


def port_builder(s):
    # DE3248, DE33FA, DE3BD6: plane buffers. DE38BA, DE395A,
    # DE405C, DE4255: borrowed shape pointers.
    s = block(s, 'struct D31VtIface\n', 'struct D31Mgr\n', '')
    s = edit(s, 'D31Tbl2* __cdecl hkMemoryRouter_getInstance();', '')
    s = block(s, 'struct Allocator\n', 'struct OutputShape\n', '')
    s = edit(s, 'D31Tbl2* holder = hkMemoryRouter_getInstance();', 'hkMemoryRouter& holder = hkMemoryRouter::getInstance();', 7)
    s = edit(s, 'FUN_00c90940(reinterpret_cast<Allocator*>(holder->sub), this, 4);',
             'hkArrayUtil::_reserveMore(holder.heap(), this, 4);')
    s = edit(s, 'Allocator* a = reinterpret_cast<Allocator*>(holder->sub);', 'hkMemoryAllocator& a = holder.heap();', 2)
    s = edit(s, 'hkArrayUtil__reserve(a, (&self), wanted, 16);', 'hkArrayUtil::_reserve(a, &self, wanted, 16);')
    s = edit(s, 'a->freeChunk(self.m_data,', 'a.bufFree(self.m_data,')
    s = edit(s, 'allocatePlaneItems(Allocator& a,', 'allocatePlaneItems(hkMemoryAllocator& a,')
    s = edit(s, 'a.allocateChunk(bytes)', 'a.bufAlloc(bytes)')
    s = edit(s, 'reinterpret_cast<Allocator*>(hkMemoryRouter_getInstance()->sub)->allocate(',
             'hkMemoryRouter::getInstance().heap().blockAlloc(', 2)
    s = edit(s, 'reinterpret_cast<Allocator*>(holder->sub)->allocate(', 'holder.heap().blockAlloc(', 2)
    s = edit(s, 'allocatePlaneItems(*reinterpret_cast<Allocator*>(holder->sub), count)', 'allocatePlaneItems(holder.heap(), count)')
    s = edit(s, 'Allocator* allocator = reinterpret_cast<Allocator*>(holder->sub);', 'hkMemoryAllocator& allocator = holder.heap();')
    s = edit(s, 'allocator->freeChunk(', 'allocator.bufFree(')
    s = edit(s, 'allocator->allocateChunk(', 'allocator.bufAlloc(')
    return HEADERS + s + '\nstatic_assert(sizeof(PlaneVector) == 16 && sizeof(OutputArray) == 12);\n'


def port_viewer(s):
    s = block(s, '#include "../../../../../../../include/hkThreadMemory.h"', 'void* __cdecl hkpConvexRadiusViewer_create();', HEADERS)
    s = block(s, 'struct Heap\n', 'struct Destructor\n', '')
    s = block(s, 'struct Allocator\n', 'struct PairList\n', '')
    for line in ('extern hkThreadMemory* hkMemoryRouter_getInstance();',
                 'void ResizeAudioStream(Allocator* mem, PairList* array, unsigned int sizeElem);',
                 'hkThreadMemory* __cdecl hkMemoryRouter_getInstance() throw();',
                 'void __cdecl ResizeAudioStream(hkMemoryAllocator* mem, void* array, int sizeElem) throw();',
                 'extern "C" hkThreadMemory* __cdecl hkMemoryRouter_getInstance();',
                 'void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);'):
        s = edit(s, line, '')
    s = edit(s, 'hkThreadMemory* holder = hkMemoryRouter_getInstance();', 'hkMemoryRouter& holder = hkMemoryRouter::getInstance();', 2)
    s = edit(s, '((Heap*)holder->m_pMemoryAllocator)->free(this, allocationSize);', 'holder.heap().blockFree(this, allocationSize);')
    s = edit(s, 'hkThreadMemory* pAllocHolder = hkMemoryRouter_getInstance();', 'hkMemoryRouter& pAllocHolder = hkMemoryRouter::getInstance();')
    s = edit(s, '((Allocator*)pAllocHolder->m_pMemoryAllocator)->Alloc(16)', 'pAllocHolder.heap().blockAlloc(16)')
    s = edit(s, 'ResizeAudioStream((Allocator*)holder->m_pMemoryAllocator, pList, 4);', 'hkArrayUtil::_reserveMore(holder.heap(), pList, 4);')
    s = edit(s, 'hkThreadMemory* r = hkMemoryRouter_getInstance();', 'hkMemoryRouter& r = hkMemoryRouter::getInstance();')
    s = edit(s, 'ResizeAudioStream(&r->heap(), list, 4);', 'hkArrayUtil::_reserveMore(r.heap(), list, 4);')
    s = edit(s, 'hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()', 5)
    s = edit(s, 'hkMemoryRouter_getInstance()->allocateChunk(0x44)', 'hkMemoryRouter::getInstance().heap().blockAlloc(0x44)')
    # Preserve the volatile heap read and signed capacity check at D68B58.
    s = block(s, '    hkThreadMemory* h = hkMemoryRouter_getInstance();', '    int cap = (int)(a->m_iCapacity',
              '    volatile hkMemoryRouter& h = hkMemoryRouter::getInstance();\n'
              '    hkMemoryAllocator* alloc = h.m_heap;\n')
    return edit(s, 'hkArrayUtil__reserve(alloc, a,', 'hkArrayUtil::_reserve(*alloc, a,')


def port_viewer_arrays(s, path):
    if path == JOB:
        return port_job(s)
    if path == BUILDER:
        return port_builder(s)
    if path == VIEWER:
        return port_viewer(s)
    return s
