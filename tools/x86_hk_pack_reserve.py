"""Win32 packfile, ragdoll and collision arrays using the game heap."""
from x86_doors import block, edit

WRITER = 'src/havok/common/serialize/packfile/binary/hkbinarypackfilewriter.cpp'
STAGING = 'src/staging/blk_00cc0000_o2.cpp'


def port_writer(s):
    # DB8E13/DB8EB0: patch sort indices and patch pointers. The map
    # interfaces also use S_00db8670_Heap; keep their signatures separate.
    s = edit(s, 'return *(hkMemoryRouter*)hkMemoryRouter_getInstance();',
             'return hkMemoryRouter::getInstance();')
    s = edit(s, 'void __cdecl hkArrayUtil__reserve(S_00db8670_Heap& mem, void* array, int numElem, int sizeElem) throw();', '')
    for method, count in (('_clearAndDeallocate', 1), ('GrowArrayCapacity', 1), ('_setSize', 2)):
        s = edit(s, 'void ' + method + '(S_00db8670_Heap& alloc', 'void ' + method + '(hkMemoryAllocator& alloc', count)
    s = edit(s, '        _clearAndDeallocate((S_00db8670_Heap&)S_GetRouter().heap());',
             '        _clearAndDeallocate(S_GetRouter().heap());')
    s = edit(s, '_setSize((S_00db8670_Heap&)S_GetRouter().heap(),', '_setSize(S_GetRouter().heap(),', 2)
    s = edit(s, 'alloc.ReturnMemory(m_data, getCapacity() * sizeof(T));',
             'alloc.bufFree(m_data, getCapacity() * sizeof(T));')
    s = edit(s, 'hkArrayUtil__reserve(alloc, this, newSize, sizeof(T));',
             'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));')

    # DBC9FD/DBCB7A reserve two int buffers; DBCB12/DBCC2C free
    # capacity * 4 via slot +10h only for owned storage.
    s = edit(s, 'struct ReserveAllocator;\n', '')
    s = block(s, 'extern void __cdecl hkArrayUtil__reserve(void*, void*, int, int);\nstruct ReserveAllocator',
              'template <class T> __forceinline void ArrayBase<T>::reserve',
              'static_assert(sizeof(ArrayBase<int>) == 12 && offsetof(hkMemoryRouter, m_heap) == 0x10);\n')
    router = '(ReserveAllocator&)((hkMemoryRouter*)hkMemoryRouter_getInstance())->'
    s = edit(s, router + 'heap()', 'hkMemoryRouter::getInstance().heap()', 3)
    s = edit(s, router + 'getHeap()', 'hkMemoryRouter::getInstance().heap()')
    s = edit(s, 'ReserveAllocator& allocator', 'hkMemoryAllocator& allocator', 4)
    s = edit(s, 'hkArrayUtil__reserve(&allocator, this, newCapacity, sizeof(T));',
             'hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));')
    return edit(s, 'allocator.release(data, (capacity & 0x3fffffff) * sizeof(T));',
                'allocator.bufFree(data, (capacity & 0x3fffffff) * sizeof(T));', 2)


def port_staging(s):
    # CDB46D, CDB57A, CDB630, CDB6C1, CCFF2B: the same growth policy
    # for control data, parent indices, transforms and shape pointers.
    s = edit(s, 'S_00cc4b90_Alloc& alloc,int n', 'hkMemoryAllocator& alloc,int n', 2)
    s = edit(s, 'hkArrayUtil__reserve(&alloc,(&self),', 'hkArrayUtil::_reserve(alloc,&self,')
    s = edit(s, 'Array_reserve(self, hkMemoryRouter_getInstance()->heap(),n)',
             'Array_reserve(self, hkMemoryRouter::getInstance().heap(),n)', 3)
    s = edit(s, 'struct FUN_00cdb400 {',
             'static_assert(sizeof(Defaults) == 48 && sizeof(Transform) == 64);\n'
             'static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10 && sizeof(hkArrayBase<short>) == 12);\n'
             'struct FUN_00cdb400 {')

    # CDE64B reserves bytes, CDE6D3 appends shorts. The temporary mark
    # array rewinds the router stack before its heap cleanup (CDE701).
    s = edit(s, 'hkMemoryRouter* router = (hkMemoryRouter*)hkMemoryRouter_getInstance();',
             'hkMemoryRouter* router = &hkMemoryRouter::getInstance();', 4)
    s = edit(s, '((hkMemoryRouter*)hkMemoryRouter_getInstance())->m_stack.',
             'hkMemoryRouter::getInstance().m_stack.')
    s = edit(s, 'hkArrayUtil__reserve(alloc, (&self), newCap, sizeof(T));',
             'hkArrayUtil::_reserve(*alloc, &self, newCap, sizeof(T));')
    s = edit(s, 'ResizeAudioStream(router->m_heap, (&self), sizeof(T));',
             'hkArrayUtil::_reserveMore(router->heap(), &self, sizeof(T));')

    # CD3739/CD37C6/CD3848/CD38C4: body pointers and indices grow by
    # four-byte items, while the two collision buffers grow by 0x70.
    s = edit(s, 'S_00cc4b90_Router* ctx=hkMemoryRouter_getInstance();',
             'hkMemoryRouter& ctx=hkMemoryRouter::getInstance();')
    s = edit(s, 'ResizeAudioStream(ctx->unk10,this,sizeof(T));',
             'hkArrayUtil::_reserveMore(ctx.heap(),this,sizeof(T));')
    s = edit(s, 'template<class T> struct PointArray {',
             'static_assert(sizeof(Collision) == 0x70);\ntemplate<class T> struct PointArray {')
    return edit(s, 'void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem) throw();', '')


def port_pack_reserve(s, path):
    if path == WRITER:
        return port_writer(s)
    if path == STAGING:
        return port_staging(s)
    return s
