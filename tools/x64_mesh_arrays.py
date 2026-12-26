"""Select verified Win32 hkgpMesh array/pool calls, not other name matches."""


def _replace(block, old, new, count=1):
    if block.count(old) != count:
        raise ValueError(f'Review mesh call: {old}')
    return block.replace(old, new)


def _arrays(block, address):
    if address in ('e15830', 'e1a7a0'):
        block = _replace(block, 'hkMemoryRouter& hkMemoryRouter_getInstance() throw();', '')
        block = _replace(block, 'void ResizeAudioStream(hkMemoryAllocator& mem, void* array, int sizeElem) throw();', '')
        block = _replace(block, 'hkMemoryRouter_getInstance().heap()', 'hkMemoryRouter::getInstancePtr()->heap()', 2)
        block = _replace(block, 'ResizeAudioStream(alloc, this, sizeof(T));',
                         'hkArrayUtil::_reserveMore(alloc, this, sizeof(T));')
        if address == 'e1a7a0':
            block = _replace(block, 'S_00e1a7a0_Block* AllocateChainedSlotBlock() throw();',
                             '''S_00e1a7a0_Block* AllocateChainedSlotBlock() throw()
    {
        static_assert(sizeof(S_00e1a7a0_Vertex) == 0x50 && sizeof(S_00e1a7a0_Block) == 0xa08);
        return FnvHavok::allocateMeshPool<0x50>(&m_kBlocks, m_kBlocks.m_data,
            m_kBlocks.m_iElementCount, m_kBlocks.m_iCapacityState);
    }''')
        return block + f'static_assert(sizeof(S_00{address}_Edge) == 8);\n'

    decl = next(line for line in block.splitlines() if line.startswith('void __cdecl hkArrayUtil__reserve('))
    block = _replace(block, decl, '')
    if address == 'e12890':
        block = block[:block.index('struct FUN_00e12890_Holder')] + block[block.index('struct FUN_00e12890_Node'):]
        block = _replace(block, 'FUN_00e12890_Holder* __cdecl hkMemoryRouter_getInstance();', '')
        block = _replace(block, 'FUN_00e12890_Holder* holder = (FUN_00e12890_Holder*)hkMemoryRouter_getInstance();',
                         'auto* router = hkMemoryRouter::getInstancePtr();')
        return _replace(block, 'hkArrayUtil__reserve(holder->m_10, triangles, need, 4);',
                        'hkArrayUtil::_reserve(router->heap(), triangles, need, 4);')
    if address == 'e12640':
        block = _replace(block, 'extern "C" hkMemoryRouter& __cdecl hkMemoryRouter_getInstance();', '')
        block = _replace(block, 'hkMemoryRouter_getInstance().heap()', 'hkMemoryRouter::getInstancePtr()->heap()')
    else:
        block = _replace(block, 'Allocator& alloc = meshHeap(hkMemoryRouter_getInstance());',
                         'auto& alloc = hkMemoryRouter::getInstancePtr()->heap();')
        block += 'static_assert(sizeof(hkGeometry::Triangle) == 16);\n'
    return _replace(block, 'hkArrayUtil__reserve(&alloc,', 'hkArrayUtil::_reserve(alloc,') + 'static_assert(sizeof(hkVector4) == 16);\n'


def port_mesh_arrays(source, path):
    if path != 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp':
        return source
    pools = {
        'e23530': ('FUN_00e23530_cls', 0x50, 'm_ppData, m_iArrayLength, m_uCapFlags'),
        'e235d0': ('FUN_00e235d0_cls', 0x1c, 'm_ppData, m_iArrayLength, m_uCapFlags'),
        'e23670': ('S_e23670_Elem', 0x14, 'm_data, m_iElementCount, m_iCapacityState'),
        'e23710': ('S_00e23710_Elem', 0x24, 'm_data, m_iElementCount, m_cap'),
    }
    for addr in ('e12640', 'e126c0', 'e12890', 'e15830', 'e1a7a0', *pools):
        ns = 'namespace fnv_00' + addr
        start = source.index(ns + ' {')
        end = source.index('}  // ' + ns, start)
        block = source[start:end]
        if block.count('// @fnv ') != 1 or '// @fnv 0x00' + addr not in block:
            raise ValueError(f'Review mesh method {addr}')
        if addr in pools:
            first, stride, args = pools[addr]
            body = block.index('\n{\n', block.index('// @fnv '))
            block = ns + ' {\n' + block[block.index('struct ' + first):body]
            block += '\n{\n    static_assert(sizeof(*this) == 12);\n'
            if first.endswith('_Elem'):
                block += f'    static_assert(sizeof({first}) == {stride} && sizeof({first[:-5]}_Block) == {stride*32+8});\n'
            block += f'    return FnvHavok::allocateMeshPool<{stride:#x}>(this, {args});\n}}\n'
        else:
            block = _arrays(block, addr)
        source = source[:start] + block + source[end:]
    return '#include "fnv_win32_mesh_pool.h"\n' + source
