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


def _mesh_cleanup(source):
    # Each of these calls is C85750 + heap at +10. Do not redirect other
    # mesh-local copies of this spelling without checking the caller.
    for addr, calls in [('e234e0', 1), ('e23860', 1), ('e239c0', 1),
                        ('e23a10', 1), ('e23af0', 2), ('e23b50', 1),
                        ('e23c70', 2), ('e23cf0', 2), ('e23d70', 2), ('e24de0', 1)]:
        ns = 'namespace fnv_00' + addr
        start = source.index(ns + ' {')
        stop = source.index('}  // ' + ns, start)
        block = source[start:stop]
        declaration = next(l for l in block.splitlines() if 'hkMemoryRouter_getInstance()' in l)
        block = _replace(block, declaration, '')
        getter = ('fnvc_adapt::' if 'namespace fnvc_adapt' in declaration else '') + 'hkMemoryRouter_getInstance()'
        router = 'hkMemoryRouter::getInstancePtr()'
        if addr == 'e23a10':
            getter += '.heap()'
            router += '->heap()'
            block += 'static_assert(sizeof(E23A10Block) == 0x488);\n'
        block = _replace(block, getter, router, calls)
        if addr == 'e239c0':
            block = block[:block.index('struct EntryHandler')] + block[block.index('struct EntryListNode'):]
            block = _replace(block, 'EntryHandlerRecord* context', 'auto* context')
            block = _replace(block, 'context->handler->Process(', 'context->heap().blockFree(')
        if addr == 'e23cf0':
            block = block[:block.index('struct FixedAllocator')] + block[block.index('struct FUN_00e23cf0_cls'):]
            block = _replace(block, 'FixedAllocator* alloc = reinterpret_cast<FixedAllocator*>(holder->m_heap);',
                             'auto& alloc = holder->heap();')
            block = _replace(block, 'alloc->FreeArray(', 'alloc.bufFree(')
        if addr in ('e23b50', 'e24de0'):
            regular = addr == 'e23b50'
            start_sub = block.index('struct SpawnedSub')
            block = block[:start_sub] + block[block.index('struct SpawnedObject'):]
            left, right = ('m_sub08', 'm_sub20') if regular else ('m_subA', 'm_subB')
            a, b = (80, 80) if regular else (20, 36)
            fields = block.index('    FUN_00e234e0_cls m_sub08;' if regular else '    SpawnedSubA m_subA;')
            block = (block[:fields] + f'    FnvHavok::MeshList<{a}> {left};\n    int unk1c;\n'
                     f'    FnvHavok::MeshList<{b}> {right};' + block[block.index('\n\n', fields):])
            for field in (right, left):
                indent = '    ' if regular else '        '
                first, second = ('FreeAllItems', 'FreeAllBlocks') if regular else ('Release1', 'Release2')
                block = _replace(block, f'{field}.{first}();\n{indent}{field}.{second}();', f'{field}.destroy();')
            block += (f'static_assert(offsetof(SpawnedObject, {left}) == 8 && '
                      f'offsetof(SpawnedObject, {right}) == 0x20);\n')
        source = source[:start] + block + source[stop:]
    source = _replace(source, 'fnv_00e23860::hkMemoryRouter_getInstance()->heap()',
                      'hkMemoryRouter::getInstancePtr()->heap()')
    source = _replace(source, '*fnv_00e23a60::hkMemoryRouter_getInstance()->m_heap',
                      'hkMemoryRouter::getInstancePtr()->heap()')
    # These resets do not own the pointer buffer. The two arrays in the
    # regular mesh have equal strides, unlike the triangulator pair.
    for addr, name, stride1, stride2 in [('e238e0', 'FUN_00e238e0_', 80, 80),
                                         ('e24a80', 'FUN_00e24a80_Class', 20, 36)]:
        source = _replace(source, 'struct ' + name + ' {', 'struct ' + name + ' {\n'
                          f'    int prefix[2]; FnvHavok::MeshList<{stride1}> vertices;\n'
                          f'    int unk1c; FnvHavok::MeshList<{stride2}> triangles;')
        body = source.index('\n{\n', source.index('// @fnv 0x00' + addr))
        end = source.index('\n}', body) + 2
        source = (source[:body] + '\n{\n    vertices.reset();\n    triangles.reset();\n}\n'
                  f'static_assert(offsetof({name}, vertices) == 8 && offsetof({name}, triangles) == 0x20);'
                  + source[end:])
    return source


def _mesh_reset(source):
    # The unit supplies its own __m128, so include the common owner only
    # after that declaration. The four named words are lanes, not globals.
    marker = 'struct Subobject { virtual void Release(unsigned int flags); };'
    source = _replace(source, marker, '#include "fnv_win32_havok_zero.h"\n' + marker)
    source = _replace(source, '    if (unkE4)\n        unkE4->Release(1);\n    unkE4 = 0;',
                      '    static_assert(offsetof(FUN_00e114c0_Class, unkE4) == 0xe4);\n'
                      '    FnvHavok::releaseMeshAttachment(unkE4);')
    for suffix in ('0', '4', '8', 'c'):
        source = _replace(source, 'extern unsigned int DAT_01267e3' + suffix + ';', '')
    source = _replace(source, 'extern __m128 g_01267e30;', '')
    source = _replace(source, 'm_kVector = g_01267e30;', 'm_kVector = ::DAT_01267e30;')
    source = _replace(source, 'extern __m128 DAT_01267e30;', '')
    source = _replace(source, 'extern float DAT_01267e30;', '')
    begin = source.index('    this->m_00 = DAT_01267e30;')
    stop = source.index('    this->m_40 =', begin)
    if source[begin:stop].count('= DAT_01267e3') != 12:
        raise ValueError('Review E22CA0 packet initialization')
    source = source[:begin] + '''    static_assert(offsetof(FUN_00e22ca0_cls, m_30) == 48);
    for (int i = 0; i < 3; ++i)
        std::memcpy(reinterpret_cast<char*>(this) + i * 16, &::DAT_01267e30, 16);
''' + source[stop:]
    source = _replace(source, '''    cv.x = DAT_01267e30;
    cv.y = DAT_01267e34;
    cv.z = DAT_01267e38;
    cv.w = DAT_01267e3c;''', '''    static_assert(sizeof(cv) == 16);
    std::memcpy(&cv, &::DAT_01267e30, sizeof(cv));''')

    lists = '''    FnvHavok::MeshList<80> vertices;
    int unk1c;
    FnvHavok::MeshList<80> triangles;
    int unk34;
'''
    tail = '''    Subobject* attachment;
    int unke8, unkec;
    __m128 vector;
    bool flag0, flag1;
'''
    reset = '    FnvHavok::resetMesh(*this, ::DAT_01267e30);'
    begin = source.index('struct TargetClass {', source.index('namespace fnv_00e157f0 {'))
    stop = source.index('}  // namespace fnv_00e157f0', begin)
    source = (source[:begin] + 'struct TargetClass {\n    int prefix[2];\n' + lists
              + '    char pad38[0xe4 - 0x38];\n' + tail
              + '    void ResetState();\n};\n// @fnv 0x00e157f0\nvoid TargetClass::ResetState() {\n'
              + reset + '\n}\n' + source[stop:])
    begin = source.index('struct FUN_00e1b750 {')
    end = source.index('\n}', source.index('// @fnv 0x00e1b750', begin))
    ctor = source[begin:end]
    ctor = ctor[:ctor.index('    volatile int f08')] + lists + ctor[ctor.index('    int* ptr38;'):]
    ctor = ctor[:ctor.index(' int unk_e4;')] + '\n' + tail + ctor[ctor.index('    volatile float f104;'):]
    ctor = _replace(ctor, '    void ResetState();', '')
    ctor = ctor[:ctor.index('    f08 = 0;')] + '''    static_assert(sizeof(*this) == 0x110 && offsetof(FUN_00e1b750, sub40) == 0x40);
    vertices = {nullptr, 0, 0x80000000u, nullptr, 0};
    triangles = {nullptr, 0, 0x80000000u, nullptr, 0};
''' + ctor[ctor.index('    vtable = &DAT_010eb000;'):]
    ctor = _replace(ctor, '    unk_e4 = 0;', '    attachment = nullptr;')
    source = source[:begin] + _replace(ctor, '    ResetState();', reset) + source[end:]
    begin = source.index('struct FUN_00e18a50_cls {')
    end = source.index('\n}', source.index('// @fnv 0x00e18a50', begin))
    dtor = source[begin:end]
    dtor = dtor[:dtor.index('    int unk08;')] + lists + dtor[dtor.index('    int unk38;'):]
    dtor = _replace(dtor, '    void hkgpMesh_dtor();\n    void ResetState();', tail + '    void hkgpMesh_dtor();')
    dtor = _replace(dtor, '    ResetState();', reset)
    dtor = _replace(dtor, '(hkMemoryRouter*)fnvc_adapt::hkMemoryRouter_getInstance()',
                    'hkMemoryRouter::getInstancePtr()', 3)
    dtor = dtor[:dtor.index('    FUN_00e234e0_* pSub20')] + '''    triangles.destroy();
    vertices.destroy();
''' + dtor[dtor.index('    m_vptr00 = (int)&DAT_0102e388;'):]
    return source[:begin] + dtor.replace('audio allocator', 'Havok heap') + source[end:]


def _attachments(source):
    # Each recipient was checked against the ECX value at E114C0.
    # The hull owner already has a concrete polymorphic builder at +E4.
    start = source.index('struct Hull {')
    end = source.index('// @fnv 0x00e13750', start)
    source = source[:start] + _replace(source[start:end], ' __declspec(nothrow) void ReleaseSubobject();', '') + source[end:]
    source = _replace(source, 'bool Hull::BuildHull() {\n ReleaseSubobject();',
                      '''bool Hull::BuildHull() {
 static_assert(offsetof(Hull, builder) == 0xe4 && sizeof(FUN_00d76ca0) == 20);
 delete builder;
 builder = nullptr;''')
    for addr, owner, anchor, field in [
            ('e11a90', 'S_00e11a90_Class', '    S_00e11a90_Node* head;', '    char pad18[0xe4 - 0x18];'),
            ('e14a90', 'E14a90Owner', '    E14a90Node* m_tris;', '    char pad30[0xe4 - 0x30];'),
            ('e1bd30', 'CutMesh', ', unke4, unke8,', '; Subobject* attachment; int unke8,'),
            ('e1ce10', 'S_e1ce10_Mesh', 'int unke4;', 'Subobject* attachment;'),
            ('e17f40', 'E17F40Hull', ',unke4,unke8,', '; Subobject* attachment; int unke8,')]:
        start = source.index('struct ' + owner + ' {')
        stop = source.index('\n};', start)
        if 'pad' in field:
            field = anchor + '\n' + field + '\n    Subobject* attachment;'
        block = _replace(source[start:stop], anchor, field)
        entry = source.index('// @fnv 0x00' + addr, stop)
        end = source.index('\n}', entry)
        declarations = block + source[stop:entry]
        obsolete = next(line for line in declarations.splitlines() if 'void ReleaseSubobject()' in line)
        declarations = _replace(declarations, obsolete, '')
        body = _replace(source[entry:end], 'ReleaseSubobject();', 'FnvHavok::releaseMeshAttachment(attachment);')
        source = source[:start] + declarations + body + source[end:]
        stop = source.index('\n};', start) + 3
        source = source[:stop] + f'\nstatic_assert(offsetof({owner}, attachment) == 0xe4);' + source[stop:]
    return source


def _mesh_items(source):
    # Keep the existing missing-item report (including break on request)
    # in the same unit rather than making unrelated pools depend on it.
    name = 'hkGeometryProcessing_PoolAllocator_hkgpMeshBase_Triangle_32_hkContainerHeapAllocator_release'
    first = source.index('struct BlockAllocAB {')
    cls = source.index('struct FUN_00e22f90_cls {', first)
    body = source.index('\n{', source.index('// @fnv 0x00e22f90', cls))
    end = source.index('\n}', body)
    diag = source[source.index('            unsigned int buf[128];', body):end]
    diag = diag[:diag.index('            ostr.FUN_00cc00e0();') + len('            ostr.FUN_00cc00e0();')]
    diagnostic = '\n'.join(line[8:] for line in diag.splitlines())
    source = (source[:first] + '''static_assert(sizeof(PoolBlockAB) == 0xa08 && offsetof(PoolBlockAB, m_iAllocatedCount) == 0xa04);
static void reportForeignMeshItem()
{
''' + diagnostic + '''
}
template<class Block>
static void releaseMeshPoolItem(Block** blocks, int& count, const void* item)
{
    if (!FnvHavok::releaseMeshItem(blocks, count, item))
        reportForeignMeshItem();
}
struct FUN_00e22f90_cls {
    PoolBlockAB** blocks;
    int numBlocks, capacity;
''' + source[source.index('    void ' + name, cls):body] + '''
{
    releaseMeshPoolItem(blocks, numBlocks, item);''' + source[end:])

    for addr, owner, arg in [
            ('e12bc0', 'VertexList', 'vertex'), ('e12e10', 'TrianglePool', 't'),
            ('e14a90', 'E14a90List', 'node'), ('e15ab0', 'MeshFaceList', 'face'),
            ('e1bd30', 'CutFreeList', 'node'), ('e1ce10', 'S_e1ce10_PoolBase', 'item'),
            ('e1f4e0', 'ObjASub8', 'v')]:
        start = source.index('struct ' + owner + ' {')
        end = source.index('// @fnv 0x00' + addr, start)
        block = source[start:end]
        decl = next(line for line in block.splitlines() if 'void ' + name in line)
        block = _replace(block, decl, '')
        args = 'blocks, numBlocks'
        site = name + '(' + arg + ');'
        if addr == 'e1ce10':
            site = 'm_pThreadAllocator.' + site
            args = 'm_pThreadAllocator.m_kBlocks, m_pThreadAllocator.m_iBlockCount'
            block = _replace(block, '    void* AllocateChainedSlotBlock() throw(); // allocate a new block', '')
            block = _replace(block, '(S_e1ce10_Block<T>*)AllocateChainedSlotBlock()',
                             'FnvHavok::allocateMeshPool<80>(this, m_kBlocks, m_iBlockCount, m_blocksCapacity)')
            block += 'static_assert(sizeof(S_e1ce10_Vertex) == 80 && sizeof(S_e1ce10_Triangle) == 80);\n'
        elif addr == 'e1bd30':
            block = _replace(block, '    CutBlock* AllocateChainedSlotBlock();', '''    CutBlock* AllocateChainedSlotBlock() {
        static_assert(sizeof(CutBlock) == 0xa08 && offsetof(CutBlock, free) == 0xa00);
        return FnvHavok::allocateMeshPool<80>(this, blocks, numBlocks, capacity);
    }''')
        elif addr == 'e1f4e0':
            block = _replace(block, 'void *data; int size; int capacity; void *head;',
                             'void **data; int size; int capacity; void *head;')
            args = 'data, size'
        else:
            fields = block.index('\n') + 1
            head = block.index('* tail;' if addr == 'e15ab0' else '* m_pFirstNode;')
            block = block[:fields] + '    void** blocks;\n    int numBlocks, capacity;\n' + block[block.rindex('\n', fields, head)+1:]
            block += f'static_assert(sizeof({owner}) == 20 && offsetof({owner}, numBlocks) == 4);\n'
        block = _replace(block, site, f'releaseMeshPoolItem({args}, {arg});')
        source = source[:start] + block + source[end:]
    return source


def _orphans(source):
    # E14A90 receives the mesh itself in all five callers. Keep the
    # distinct surrounding mesh types and their own triangle head fields.
    for addr, owner, vertices, faces in [
            ('e14a90', 'E14a90Owner', 'm_verts', 'm_tris'),
            ('e17f40', 'E17F40Hull', 'vertexList', 'faces'),
            ('e1bd30', 'CutMesh', 'vertices', 'faces.head'),
            ('e1ce10', 'S_e1ce10_Mesh', 'm_kVertices', 'm_uiTriangleCount.m_pFirstNode'),
            ('e1de00', 'ThisCls', 'vertexList', 'm_2c'),
            ('e21100', 'RebuildMesh', 'vertexList', 'facePool.head')]:
        start = source.index('struct ' + owner + ' {')
        stop = source.index('\n};', start)
        entry = source.index('// @fnv 0x00' + addr, stop)
        end = source.index('\n}', entry)
        cls = source[start:stop]
        if vertices == 'vertexList':
            first = cls.index('\n')
            after = cls.index('\n', cls.index('01c;' if owner == 'ThisCls' else 'unk1c;'))
            cls = cls[:first] + '''
    int prefix[2];
    E14a90List vertexList;
    int unk1c;''' + cls[after:]
        if owner == 'ThisCls':
            cls = _replace(cls, 'TriNode* m_2c;', 'TriNode* m_2c;\n    char pad30[0xe4 - 0x30];\n    Subobject* attachment;')
        if owner == 'RebuildMesh':
            cls = _replace(cls, 'int unke4;', 'Subobject* attachment;')

        fields = ['blocks', 'numBlocks', 'm_pFirstNode', 'm_uiItemCount']
        if owner == 'CutMesh':
            fields = ['blocks', 'numBlocks', 'head', 'count']
        if owner == 'S_e1ce10_Mesh':
            fields[:2] = ['m_pThreadAllocator.m_kBlocks', 'm_pThreadAllocator.m_iBlockCount']
        args = [vertices + '.' + field for field in fields] + [faces, 'attachment']
        checks = [f'offsetof({owner}, {arg}) == {offset:#x}' for arg, offset in zip(args, [8, 12, 20, 24, 44, 228])]
        guards = '\nstatic_assert(' + ' &&\n              '.join(checks) + ');'
        call = 'FnvHavok::removeOrphanVertices(' + ', '.join(args) + ', reportForeignMeshItem);'
        body = source[entry:end]
        if owner == 'E14a90Owner':
            body = body[:body.index('\n{')] + '\n{\n    return ' + call
        else:
            decl = next(line for line in cls.splitlines() if 'void hkgpMesh_removeOrphanVertices(' in line)
            cls = _replace(cls, decl, '')
            body = _replace(body, 'hkgpMesh_removeOrphanVertices();', call)
        source = source[:start] + cls + '\n};' + guards + source[stop+3:entry] + body + source[end:]
    return source


def _mesh_positions(source):
    # E12640 has two direct PC callers, E137B8 and E14658. Both use
    # caller-owned buffers and discard the returned mesh vertex count.
    a = source.index('struct E12640VectorArrayLocalForm {')
    b = source.index('struct E12640Mesh {', a)
    source = source[:a] + '''struct E12640VectorArrayLocalForm {
    hkVector4* data;
    int size, capacity;
};
''' + source[b:]
    a = source.index('struct E12640Mesh {')
    b = source.index('\n}', source.index('// @fnv 0x00e12640', a))
    block = source[a:b]
    block = _replace(block, 'E12640Vertex* m_kVertices;', 'FnvHavok::MeshPositionNode* m_kVertices;')
    block = block[:block.index('    int numVertices =')] + '''    static_assert(offsetof(E12640Mesh, m_kVertices) == 20 && offsetof(E12640Mesh, m_iStridedVertexCount) == 24);
    return FnvHavok::appendMeshPositions(m_kVertices, m_iStridedVertexCount, positions);'''
    source = source[:a] + block + source[b:]
    for addr, owner, start in [('e13750', 'Hull', 'struct VectorArray {'),
                               ('e14620', 'CellMesh', 'struct CellArray {')]:
        a = source.index(start)
        b = source.index('\n}', source.index('// @fnv 0x00' + addr, a))
        block = source[a:b]
        decl = next(line for line in block.splitlines() if 'void hkgpMesh_fetchPositions(' in line)
        block = _replace(block, decl, '')
        if owner == 'Hull':
            block = _replace(block, 'unsigned int unk14;', 'FnvHavok::MeshPositionNode* head;')
            # Replace operator new and its old type-punning allocator.
            alloc = block.index(' static void* allocate(Allocator& heap,unsigned int bytes)')
            methods = block.index(' __declspec(nothrow) void hkgpConvexHull_build(', alloc)
            block = block[:alloc] + ''' static void* operator new(size_t bytes) {
  static_assert(offsetof(FUN_00d76ca0, memorySize) == 4);
  return FnvHavok::allocateMeshObject(bytes);
 }
''' + block[methods:]
            block = _replace(block, 'Allocator& heap', 'hkMemoryAllocator& heap')
            block = _replace(block, 'heap.freeBlock(data,', 'heap.bufFree(data,')
            block = _replace(block, 'meshHeap(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstancePtr()->heap()', 2)
        else:
            block = _replace(block, 'struct CellMesh {', '''struct CellMesh {
    int prefix[5];
    FnvHavok::MeshPositionNode* head;
    int count;''')
            block = _replace(block, 'hkMemoryRouter& router = hkMemoryRouter_getInstance();',
                             'auto& heap = hkMemoryRouter::getInstancePtr()->heap();', 3)
            block = _replace(block, 'ResizeAudioStream(reinterpret_cast<Allocator*>(router.m_heap), this, sizeof(T));',
                             'hkArrayUtil::_reserveMore(heap, this, sizeof(T));', 3)
            block = _replace(block, 'Allocator& heap = meshHeap(hkMemoryRouter_getInstance());',
                             'auto& heap = hkMemoryRouter::getInstancePtr()->heap();')
            block = _replace(block, 'heap.freeBlock(data,', 'heap.bufFree(data,')
            block = _replace(block, '    BuildInput input;', '''    static_assert(sizeof(CellVec) == 16 && sizeof(CellBounds) == 32 && sizeof(BuildInput) == 12);
    BuildInput input;''')
        block = _replace(block, 'hkgpMesh_fetchPositions(vertices);',
                         f'''static_assert(offsetof({owner}, head) == 20 && offsetof({owner}, count) == 24);
    FnvHavok::appendMeshPositions(head, count, vertices);''')
        source = source[:a] + block + source[b:]
    # E1D960 allocates the mesh, not a hull builder. Both write the
    # allocation size word at +4 before entering the constructor.
    source = _replace(source, 'FUN_00d76ca0::allocate(meshHeap(hkMemoryRouter_getInstance()), 0x110)',
                      'FnvHavok::allocateMeshObject(sizeof(FUN_00e1b750))')
    return source


def _mesh_bounds(source, path):
    header = '#include "fnv_win32_mesh_bounds.h"'
    if path == 'src/staging/blk_00e00000_od_o2_nood_variant.cpp':
        start = source.index('struct S_00e11530_Node\n{')
        entry = source.index('// @fnv 0x00e11530', start)
        end = source.index('\n}', entry)
        body = _replace(source[entry:end], 'S_00e11530_Node* node = unk14;', 'auto* node = head;')
        body = _replace(body, '__m128 value = unk14->bounds;',
                        '__m128 value;\n    std::memcpy(&value, node->position, 16);')
        body = _replace(body, 'value = node->bounds;', 'std::memcpy(&value, node->position, 16);')
        return source[:start] + header + '\n\n' + body + source[end:]

    if path.endswith('/hkgeometryprocessing_gs_nogs_variant.cpp'):
        # DEDBC4 consumes both packets; DEDCAC grows the Vec4 output.
        source = _replace(source, 'struct Owner\n{\n    void ProcessEntries_00e11530(Vec4Pair* out);',
                          header + '\nstruct Owner : S_00e11530_Owner\n{')
        source = _replace(source, 'mesh->ProcessEntries_00e11530(&pair);',
                          'mesh->ProcessEntries_00e11530(pairStorage);')
        source = _replace(source, 'extern Vec4 DAT_01267e30;', '#include "fnv_win32_havok_zero.h"')
        source = _replace(source, 'cur = DAT_01267e30;', 'curStorage = DAT_01267e30;')
        source = _replace(source, 'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();', '')
        source = _replace(source, 'hkMemoryRouter* holder = hkMemoryRouter_getInstance();',
                          'auto* holder = hkMemoryRouter::getInstancePtr();')
        source = _replace(source, 'void __cdecl ResizeAudioStream(void* mem, Vec4Array* array, int sizeElem);',
                          '#include "hkArray.h"\nstatic_assert(sizeof(Vec4) == 16 && sizeof(Vec4Array) == 12);')
        return _replace(source, 'ResizeAudioStream(holder->m_heap, points, 0x10);',
                        'hkArrayUtil::_reserveMore(holder->heap(), points, sizeof(Vec4));')

    # E14717 uses the very same explicit output argument as DEDBC4.
    start = source.index('struct CellMesh {')
    stop = source.index('    float ProcessAndReturnValue_00e13660', start)
    source = source[:start] + header + '\nstruct CellMesh : S_00e11530_Owner {\n    int count;\n' + source[stop:]
    return _replace(source, 'pending.push(ProcessEntries_00e11530());', '''__m128 packets[2];
    CellBounds initial;
    std::memcpy(&initial, ProcessEntries_00e11530(packets), sizeof(initial));
    pending.push(initial);''')


def _mesh_random(source, path):
    header = '#include "fnv_win32_mesh_random.h"'
    if path == 'src/staging/blk_00d40000_o2.cpp':
        start = source.index('struct FUN_00d5d660_cls\n{')
        entry = source.index('// @fnv 0x00d5d660', start)
        return source[:start] + header + '\n' + source[entry:]

    if path.endswith('/hkgeometryprocessing_gs_nogs_variant.cpp'):
        # DEDC53: preserve the externally supplied generator's state.
        source = _replace(source, 'struct Obj\n{\n    void NextFloat4(Vec4* p);\n};',
                          header + '\nstruct Obj : FUN_00d5d660_cls {};')
        return _replace(source, 'rndGenerator->NextFloat4(&cur);',
                        'rndGenerator->NextFloat4(curStorage.m128_f32);')

    # D5C305 initializes both words from the number of input vertices.
    start = source.index('struct MeanCovArrayHeap')
    end = source.index('struct MeanCovObbRandom', start)
    block = source[start:end]
    block = _replace(block, 'D5C110Allocator&', 'hkMemoryAllocator&', 4)
    block = _replace(block, 'hkMemoryRouter_getInstance().heap()', 'hkMemoryRouter::getInstancePtr()->heap()')
    block = _replace(block, 'heap.ReturnMemory(', 'heap.bufFree(')
    block = _replace(block, 'hkArrayUtil__reserve(&heap,', 'hkArrayUtil::_reserve(heap,')
    source = source[:start] + '#include "hkArray.h"\n#include "hkMemoryRouter.h"\n' + block + source[end:]
    source = _replace(source, 'void __cdecl hkArrayUtil__reserve(void*, void*, int, int);', '', 2)
    source = _replace(source, 'struct MeanCovObbRandom\n{\n    int seed0, seed1;\n    void NextFloat4(Vec4& out);\n};', header)
    return _replace(source, '''            MeanCovObbRandom random;
            random.seed0 = numVertices;
            random.seed1 = numVertices;
            LocalM128 delta;
            random.NextFloat4((Vec4&)delta);''', '''            FUN_00d5d660_cls random{numVertices, numVertices};
            LocalM128 delta;
            random.NextFloat4(delta.m128_f32);''')


def _mesh_edge(source, path):
    header = '#include "fnv_win32_mesh_edge.h"\n'
    if path.startswith('src/staging/'):
        start = source.index('struct PointerSlotArray\n{')
        end = source.index('struct EdgeProcessor', start)
        if source[start:end].count('DAT_0126ebe8') != 5:
            raise ValueError('Review E195C0 empty edge binding')
        return header + source[:start] + '''inline void registerEdge(EdgeNode* node, int tag)
{
    static_assert(offsetof(EdgeNode, edges) == 0x14);
    const auto edge = FnvHavok::emptyMeshEdge();
    node->edges[tag] = edge.triangle + edge.index;
    if (edge.triangle)
        reinterpret_cast<EdgeNode*>(edge.triangle)->edges[edge.index] =
            reinterpret_cast<unsigned>(node) + tag;
}
''' + source[end:]

    for address in ('ebf0', 'ebe8', 'ebec'):
        source = _replace(source, 'extern unsigned int DAT_0126' + address + ';', '')
    if path.endswith('_variant.cpp'):
        start = source.index('    __forceinline static const S00e1c5e0_Edge& null()')
        end = source.index('    __forceinline S00e1c5e0_Edge(', start)
        return header + source[:start] + '''    __forceinline static S00e1c5e0_Edge null()
    {
        const auto e = FnvHavok::emptyMeshEdge();
        return S00e1c5e0_Edge(reinterpret_cast<S00e1c5e0_Triangle*>(e.triangle), e.index);
    }
''' + source[end:]

    start = source.index('    if ((DAT_0126ebf0 & 1u) == 0)')
    end = source.index('\n}', start)
    source = source[:start] + '''    const auto e = FnvHavok::emptyMeshEdge();
    this->m_4c = e.triangle;
    this->m_50 = e.index;''' + source[end:]
    start = source.index('    static __forceinline const MeshLocation& none()')
    end = source.index('    MeshLocation()', start)
    source = source[:start] + '''    static __forceinline MeshLocation none() {
        const auto e = FnvHavok::emptyMeshEdge();
        return MeshLocation(e.triangle, e.index);
    }
''' + source[end:]
    start = source.index('static __forceinline Pair nextBlank(')
    end = source.index('\n', start)
    source = source[:start] + '''static __forceinline Pair nextBlank() {
    const auto e = FnvHavok::emptyMeshEdge();
    Pair r;
    r.a = e.triangle;
    r.b = e.index;
    return r;
}''' + source[end:]
    source = _replace(source, '''        unsigned state;
        for (;;) {
state=DAT_0126ebf0;selection.first=nextBlank(state);selection.second=nextBlank(state);''', '''        for (;;) {
            selection.first=nextBlank(); selection.second=nextBlank();''')
    return header + 'FnvHavok::MeshEdgeStorage FnvHavok::meshEdgeStorage{};\n' + source


def _mesh_query(source, path):
    header = '#include "fnv_win32_mesh_query.h"\n'
    if path.endswith('/hkgeometryprocessing_gs_nogs_variant.cpp'):
        start = source.index('struct Owner : S_00e11530_Owner')
        end = source.index('\n};', start) + 3
        source = source[:start] + header + 'struct Owner : FUN_00e13660_cls {};' + source[end:]
        source = _replace(source, '    Vec4& scratch = *(Vec4*)&scratchStorage;', '')
        source = _replace(source, '    unsigned char flag;', '    bool flag;')
        return _replace(source, 'mesh->ProcessAndReturnValue_00e13660(&cur, &scratch, &flag);',
                        'mesh->squaredDistanceToPoint(curStorage, scratchStorage, &flag);')

    # Move the existing E13660 entry below the typed result definition.
    start = source.index('struct S_00e13660_Res {')
    marker = source.index('// @fnv 0x00e13660', start)
    body = source.index('\n{', marker)
    end = source.index('\n}', body) + 2
    distance = source[marker:body] + '''
{
    alignas(16) MeshResult local;
    alignas(16) MeshPoint point;
    std::memcpy(&point, reinterpret_cast<const void*>(a1), sizeof(point));
    locate(&point, &local);
    if (pbFlag) *pbFlag = local.m_kHitFlags.data != 0;
    *out = local.m_dir.m_vComponents;
    return local.m_fHitFraction;
}
'''
    source = source[:start] + header + source[end:]
    source = _replace(source, 'struct MeshPoint { unsigned int x, y, z, w; };', '')
    start = source.index('// hkgpMesh: triangle tree at +0x40')
    end = source.index('// Finds the mesh triangle closest', start)
    source = source[:start] + '''
static_assert(alignof(MeshResult) == 16 && offsetof(MeshResult, m_dir) == 0);
static_assert(offsetof(MeshResult, m_kPoint) == 0x30 && offsetof(MeshResult, m_fHitFraction) == 0x40);
static_assert(offsetof(MeshResult, m_kHitFlags) == 0x44 && offsetof(MeshResult, m_bHasHit) == 0x48);
static_assert(sizeof(MeshHit) == 12 && offsetof(MeshHit, m_loc) == 4);

MeshResult::MeshResult() : m_bHasHit(0, MeshLocation(0, 0)) {
    const FUN_00e22ca0_cls init;
    static_assert(sizeof(init) == 0x54 && offsetof(FUN_00e22ca0_cls, m_40) == 0x40);
    static_assert(offsetof(FUN_00e22ca0_cls, m_44) == 0x44 && offsetof(FUN_00e22ca0_cls, m_48) == 0x48);
    std::memcpy(&m_dir.m_vComponents, &init.m_00, 16);
    std::memcpy(&m_vHitNormal.m_vComponents, &init.m_10, 16);
    std::memcpy(&m_bary.m_vComponents, &init.m_20, 16);
    // E22CA0 deliberately does not write m_kPoint.
    m_fHitFraction = init.m_40;
    m_kHitFlags.data = init.m_44;
    m_bHasHit = MeshHit(init.m_48, MeshLocation(init.m_4c, init.m_50));
}
''' + distance + source[end:]
    source = _replace(source, 'hkVector4_ProcessEntries_00d1dbb0(&m_iValueAt40, x, &q);',
                      'hkVector4_ProcessEntries_00d1dbb0(tree, x, &q);')
    # Copy the fourth packet as object representation, not uninitialized floats.
    source = _replace(source, '        m_kPoint = o.m_kPoint;',
                      '        std::memcpy(&m_kPoint.m_vComponents, &o.m_kPoint.m_vComponents, 16);')
    start = source.index('struct Ex_Scratch {')
    end = source.index('struct __declspec(align(16)) LocalVec', start)
    source = source[:start] + source[end:]
    source = _replace(source, '''struct Ex_Target {
    void locate(LocalVec* x, Ex_Scratch* location);
};''', '')
    source = _replace(source, '''                Ex_Scratch obj;
                obj.FUN_00e22ca0();
                ((Ex_Target*)(*(volatile unsigned int*)&classifier))->locate(&a, &obj);
                if ((int)obj.m_44 == (int)removeInside) {''', '''                MeshResult obj;
                alignas(16) MeshPoint point;
                std::memcpy(&point, &a.value, sizeof(point));
                reinterpret_cast<hkgpMesh*>(classifier)->locate(&point, &obj);
                if ((int)obj.m_kHitFlags.data == (int)removeInside) {''')

    start = source.index('struct S_00e14160_Node {')
    stop = source.index('    float hkgpMesh_evaluatePlanarSymmetry(', start)
    source = source[:start] + '''using S_00e14160_Node = FnvHavok::MeshPositionNode;
static __forceinline __m128 symmetryPosition(const S_00e14160_Node* node) {
    __m128 p;
    std::memcpy(&p, node->position, sizeof(p));
    return p;
}
''' + source[source.index('struct S_00e14160_Tri {', start):source.index('struct S_00e14160 {', start)] + '''struct S_00e14160 : FUN_00e13660_cls {
''' + source[stop:]
    source = _replace(source, 'S_00e14160_Node* n = m_kNodeCollection; n; n = n->m_next',
                      'S_00e14160_Node* n = head; n; n = n->next')
    for node in ('n', 't->m_kPointA', 't->m_kPointB', 't->m_iThirdValue'):
        source = _replace(source, node + '->m_pos.q()', 'symmetryPosition(' + node + ')')
    source = _replace(source, '        hkVector4 out;\n        p.q()', '        __m128 out;\n        p.q()', 2)
    source = _replace(source, 'ProcessAndReturnValue_00e13660(p, &out, 0)',
                      'squaredDistanceToPoint(p.q(), out, nullptr)', 2)
    for owner in ('CollideShape', 'CellMesh', 'S_00e16e50'):
        start = source.index('struct ' + owner + ('\n' if owner == 'CollideShape' else ' '))
        end = source.index('\n', source.index('ProcessAndReturnValue_00e13660(', start))
        source = source[:start] + 'struct ' + owner + ' : FUN_00e13660_cls {' + source[end:]
    source = _replace(source, '''    unsigned char flag = 0;
    Float4Bits cv;''', '''    bool flag = false;
    __m128 cv;''')
    source = _replace(source, 'this->ProcessAndReturnValue_00e13660(point, (const __m128*)&cv, &flag)',
                      '(double)squaredDistanceToPoint(*point, cv, &flag)')
    source = _replace(source, '), *(__m128*)&cv), *projection);', '), cv), *projection);')
    source = _replace(source, '''        CellVec closest;
        float distance = ProcessAndReturnValue_00e13660(center, &closest, &inside);''',
                      '''        __m128 closest;
        float distance = squaredDistanceToPoint(center, closest, &inside);''')
    source = _replace(source, '''    MeshPacketCallLocal_00e16e50 tmp0;
    MeshPacketCallLocal_00e16e50 tmp = tmp0;''', '    __m128 tmp;')
    source = _replace(source, 'sqrt(ProcessAndReturnValue_00e13660(point, &tmp, &flag))',
                      'sqrt((double)squaredDistanceToPoint(*point, tmp, &flag))', 2)
    return _replace(source, '_mm_mul_ps(b, *(__m128*)&tmp)', '_mm_mul_ps(b, tmp)')


def port_mesh_arrays(source, path):
    if path == 'src/staging/blk_00e00000_od_o2_nood_variant.cpp':
        source = _mesh_edge(source, path)
    if path == 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh_ehsc_noehsc_variant.cpp':
        return _mesh_edge(source, path)
    if path in ('src/staging/blk_00d40000_o2.cpp',
                'src/havok/common/internal/convexhull/hkgeometryutility_ehsc_noehsc_variant_rtm_variant.cpp',
                'src/havok/common/internal/geometryprocessing/hkgeometryprocessing_gs_nogs_variant.cpp'):
        source = _mesh_random(source, path)
    if path in ('src/staging/blk_00e00000_od_o2_nood_variant.cpp',
                'src/havok/common/internal/geometryprocessing/hkgeometryprocessing_gs_nogs_variant.cpp'):
        source = _mesh_bounds(source, path)
        return source if path.startswith('src/staging/') else _mesh_query(source, path)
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
    source = _attachments(_mesh_reset(_mesh_cleanup(source)))
    source = _mesh_edge(source, path)
    source = _orphans(_mesh_items(source))
    source = _mesh_query(_mesh_bounds(_mesh_positions(source), path), path)
    return '#include "fnv_win32_mesh_reset.h"\n' + source
