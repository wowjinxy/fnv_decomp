"""Route Win32 dirty-island operations to the shared world and allocator."""

from x64_startup_tasks import replace_region


def _world_arrays(source):
    # PC C85750 returns the TLS router. D282C0 gets scratch storage at
    # +0C but grows the persistent group counts using the heap at +10.
    source = replace_region(source, 'class BSAudio;\nnamespace fnv_00d282c0 {',
                            '// hkArray<int>::setSize', 'namespace fnv_00d282c0 {\n')
    # Delete only the private router and array declarations being replaced.
    source = replace_region(source, 'struct Heap\n{\n    virtual void unk0();\n    virtual void unk4();\n    virtual void unk8();\n    virtual void unkC();\n    virtual void freeMemory(',
                            'template <class T> struct Array\n')
    source = replace_region(source, 'struct Heap\n{\n    int unk00;\n    int unk04;\n    int unk08;\n    int unk0c;\n    void* allocator;',
                            '// Collects actions from the fixed island')
    source = replace_region(source, 'struct Holder\n{\n    int unk00;\n    int unk04;\n    int unk08;\n    int unk0C;\n    void* m_pAllocator;',
                            'void __cdecl hkpWorldOperationUtil_removeConstraintImmediately(int aCtx')
    source = replace_region(source, 'struct TaskHeap\n{\n    virtual void slot0();\n    virtual TaskNode* alloc(int size);',
                            "// Sets b's parent to a")
    for old, new, count in [
        ('void __cdecl hkArrayUtil__reserve(void*, void*, int, int);', '', 2),
        ('void __cdecl ResizeAudioStream(void*, void*, int);', '', 2),
        ('void ResizeAudioStream(void* mem, void* array, int sizeElem);', '', 1),
        ('void __cdecl hkArrayUtil__reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem);', '', 1),
        ('audio()->temp()', 'hkMemoryRouter::getInstancePtr()->temp()', 2),
        ('audio()->heap()', 'hkMemoryRouter::getInstancePtr()->heap()', 1),
        ('hkArrayUtil__reserve(alloc, &a,', 'hkArrayUtil::_reserve(alloc, &a,', 1),
        ('void ResizeAudioStream(void* mem, S00cb5310_List* array, int sizeElem);', '', 1),
        ('hkMemoryRouter* p = reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance());',
         'auto* p = hkMemoryRouter::getInstancePtr();', 1),
        ('ResizeAudioStream(p->m_heap, list, 4);', 'hkArrayUtil::_reserveMore(p->heap(), list, sizeof(void*));', 1),
        ('MemoryContext* memory = hkMemoryRouter_getInstance();', 'auto* memory = hkMemoryRouter::getInstancePtr();', 2),
        ('fnv_00cb5dd0::ResizeAudioStream(memory->heap, this, 4);',
         'hkArrayUtil::_reserveMore(memory->heap(), this, sizeof(T*));', 1),
        ('Heap* heap = memory->heap;', 'auto& heap = memory->heap();', 1),
        ('heap->freeMemory(scratch.data,', 'heap.bufFree(scratch.data,', 1),
        ('Heap* heap = hkMemoryRouter_getInstance();', 'auto* heap = hkMemoryRouter::getInstancePtr();', 1),
        ('Heap* heap2 = hkMemoryRouter_getInstance();', 'auto* heap2 = hkMemoryRouter::getInstancePtr();', 1),
        ('ResizeAudioStream(heap->allocator, actionsToBeMoved, 4);',
         'hkArrayUtil::_reserveMore(heap->heap(), actionsToBeMoved, sizeof(Cell));', 1),
        ('ResizeAudioStream(heap2->allocator, other, 4);', 'hkArrayUtil::_reserveMore(heap2->heap(), other, sizeof(Cell));', 1),
        ('hkMemoryAllocator& a = hkMemoryRouter_getInstance()->heap();',
         'hkMemoryAllocator& a = hkMemoryRouter::getInstancePtr()->heap();', 1),
        ('hkArrayUtil__reserve(&a, this, newSize, sizeof(T));', 'hkArrayUtil::_reserve(a, this, newSize, sizeof(T));', 1),
        ('S_00c6aca0_Router* r = hkMemoryRouter_getInstance();', 'auto* r = hkMemoryRouter::getInstancePtr();', 2),
        ('ResizeAudioStream(&r->heap(), this, sizeof(T));', 'hkArrayUtil::_reserveMore(r->heap(), this, sizeof(T));', 1),
        ('ResizeAudioStream(r->m10, this, 4);', 'hkArrayUtil::_reserveMore(r->heap(), this, sizeof(void*));', 1),
        ('Holder* pHolder = hkMemoryRouter_getInstance();', 'auto* pHolder = hkMemoryRouter::getInstancePtr();', 2),
        ('ResizeAudioStream(pHolder->m_pAllocator, removedConstraints, 4);',
         'hkArrayUtil::_reserveMore(pHolder->heap(), removedConstraints, sizeof(void*));', 2),
        ('hkArrayUtil__reserve(a, (&self), newSize, sizeof(T));', 'hkArrayUtil::_reserve(a, &self, newSize, sizeof(T));', 1),
        ('S55Array__setSize(arr, hkMemoryRouter_getInstance()->heap(), d);',
         'S55Array__setSize(arr, hkMemoryRouter::getInstancePtr()->heap(), d);', 1),
        ('::S_00c6aca0_Router* router = ::hkMemoryRouter_getInstance();', 'auto* router = hkMemoryRouter::getInstancePtr();', 1),
        ('TaskHeap* heap = (TaskHeap*)router->m10;\n        TaskNode* raw = heap->alloc(0x6c);',
         'TaskNode* raw = static_cast<TaskNode*>(router->heap().blockAlloc(0x6c));', 1),
        ('        router = ::hkMemoryRouter_getInstance();', '        router = hkMemoryRouter::getInstancePtr();', 1),
        ('::fnv_00cb5480::ResizeAudioStream(router->m10, list, 4);',
         'hkArrayUtil::_reserveMore(router->heap(), list, sizeof(TaskNode*));', 1),
    ]:
        if source.count(old) != count:
            raise ValueError(f'Review Havok world growth: {old}')
        source = source.replace(old, new)
    return source


def port_island(source, path):
    header = '#include "fnv_win32_island.h"\n'
    if path.endswith('/world/util/hkpworldoperationutil.cpp'):
        source = replace_region(source, 'namespace fnv_00cb5420 {', 'struct ObjB;')
        source = replace_region(source, 'namespace fnv_00cb5500 {', 'struct Cb5750_Deferred')
        source = _world_arrays(source)
        source = replace_region(source, 'namespace fnv_00cb5480 {', 'struct Cb4890_ElemArray', '''
#include "fnv_win32_island.inl"

''')
    elif path.endswith('/world/simulation/hkpsimulation.cpp'):
        source = source.replace('extern "C" void __cdecl hkpWorldOperationUtil_markIslandInactive(hkpWorld*, Island*);', '')
        source = source.replace('hkpWorldOperationUtil_markIslandInactive(island->world, island);',
                                '::hkpWorldOperationUtil_markIslandInactive(island->world, reinterpret_cast<hkpSimulationIsland*>(island));')
    elif path.endswith('/world/simulation/multithreaded/cpu/hkpcpubroadphasejob.cpp'):
        source = source.replace('extern "C" void __cdecl hkpWorldOperationUtil_markIslandInactiveMt(void* device, void* island);', '')
        source = source.replace('hkpWorldOperationUtil_markIslandInactiveMt(tl->device, setup);',
                                '::hkpWorldOperationUtil_markIslandInactiveMt(reinterpret_cast<hkpWorld*>(tl->device), '
                                'reinterpret_cast<hkpSimulationIsland*>(setup));')
    else:
        return source
    return header + source
