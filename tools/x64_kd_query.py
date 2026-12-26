"""Bind the three PC kd-tree AABB output modes to D1B4D0 on Win32."""

JOB = 'src/staging/blk_00de0000_o2.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
CLOSEST = ('src/havok/physics/collide/query/multithreaded/collisionquery/cpu/'
           'hkpcpuworldgetclosestpointsjob_gs_ehsc_nogs_noehsc_variant.cpp')
PROVIDER = 'src/staging/blk_00d00000_o2.cpp'
MIXED = 'src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils.cpp'
FIXED = 'hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b930'
INTERNAL = 'hkKdTreeAabbQueryUtils_queryAabbInternal'
HEADER = '#include "fnv_win32_kd_query.h"'


def port_kd_query(source, path):
    def edit(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review Win32 kd-tree binding in {path}: {old}')
        source = source.replace(old, new)

    if path == WORLD:
        edit('void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative(const void* tree, const S97_Aabb& aabbIn, '
             'S97_Array<unsigned long, S97_TempAllocator>& hits);', HEADER + '\nstatic_assert(sizeof(S97_Aabb) == 32);')
        edit('hkKdTreeAabbQueryUtils_queryAabbIterative(kdTree, aabb, hits);',
             'hkKdTreeAabbQueryUtils_queryAabbIterative(kdTree, &aabb, hits);')
    elif path == CLOSEST:
        edit('static void __cdecl queryAabbIterative(const KdTree*root,const hkAabb&aabb,hkKdTreeCastCollector*collector);', '')
        edit('// @fnv 0x00df6b50', HEADER + '\nstatic_assert(sizeof(hkAabb) == 32);\n// @fnv 0x00df6b50')
        edit('KdTreeAabbQuery::queryAabbIterative(kdTree,aabb,&broadPhaseCollector);',
             'hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b9b0(kdTree, &aabb, &broadPhaseCollector);')
    elif path == MIXED:
        edit('int ' + FIXED + '(int a, Inner* aabbIn, int* hitsOut, int maxHits);', HEADER)
        edit('    int* rem = &cursor;\n', '')
        edit('*rem = initial;', 'cursor = initial;')
        edit('int r = ' + FIXED + '(pFrame->m_28, in, rem, iCount);',
             'unsigned* out = reinterpret_cast<unsigned*>(cursor);\n'
             '                int r = ' + FIXED + '(reinterpret_cast<QueryObj*>(pFrame->m_28), &box, &out, iCount);')
    elif path == JOB:
        edit('extern "C" const char str_010db918[];', '')
        edit('extern "C" const char str_010c41f8[];', '')
        edit('entry->label = str_010db918;', 'entry->label = "TtCpuKdTreeAabb";')
        edit('entry->label = str_010c41f8;', 'entry->label = "Et";')
        edit('int __cdecl ' + FIXED + '(void* processor, WorkItem* aabbIn, unsigned int* hitsOut, int maxHits);',
             HEADER + '''
static_assert(sizeof(WorkItem) == 48 && offsetof(WorkItem, processed) == 40);
static_assert(offsetof(WorkQueue, tasks) == 36 && offsetof(WorkQueue, processors) == 48);''')
        edit('unsigned int value = item->value;', 'unsigned* value = reinterpret_cast<unsigned*>(item->value);')
        edit(FIXED + '(processor, item, &value, remaining);',
             FIXED + '(static_cast<QueryObj*>(processor), item, &value, remaining);')
    elif path == PROVIDER:
        # Both timer pairs use the same DWORD TLS index as the CPU jobs.
        edit('extern unsigned int DAT_0126835c;', 'extern unsigned long DAT_0126835c;')
        # DF6BCB installs 010DB92C: DF6DC0 deleting destructor thunk,
        # DF6B30 hit callback with a hidden one-byte result buffer.
        edit(source[source.index('struct S00d1b4d0_Result\n'):source.index('struct S00d1b4d0_Aabb\n')], '')
        edit(source[source.index('struct S00d1b4d0_List\n'):source.index('struct S00d1b4d0_Id\n')],
             'using S00d1b4d0_List = hkArrayBase<hkPrimitiveId>;\n')
        edit('S00d1b4d0_Callback* collector', 'hkKdTreeCastCollector* collector')
        edit('collector->slot1(id)', 'collector->ReportHit(primitive)')
        edit('extern char DAT_010cd648[];', '')
        edit('extern char DAT_010c41f8[];', '')
        edit('*(const char**)cur = DAT_010cd648;', '*(const char**)cur = "TtqueryAabb";')
        edit('*(const char**)cur = DAT_010c41f8;', '*(const char**)cur = "Et";')
        edit('void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative(QueryObj* tree, int aabbIn, int hits)',
             'void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative(const void* tree, const void* aabbIn, S00d1b4d0_List& hits)')
        edit('void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b9b0(QueryObj* pQuery, int p1, int p2)',
             'void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b9b0(const void* pQuery, const void* box, hkKdTreeCastCollector* visitor)')
        # All direct references are reads (D1B280, D1B290, D1B4D0).
        edit('extern LocalM128 DAT_011b3810;', '', 2)
        edit('// @fnv 0x00d1b280', '''alignas(16) LocalM128 DAT_011b3810 = {{
    1.0f/65535.0f, 1.0f/65535.0f, 1.0f/65535.0f, 1.0f/65535.0f
}};
// @fnv 0x00d1b280''')
        edit('extern "C" void __cdecl ' + INTERNAL +
             '(int, int, const LocalM128*, const int*, int, int, int, int, int, int);', '')
        types = source[source.index('struct S00d1b4d0_Node\n'):source.index('void __cdecl ResizeAudioStream(void*, void*, int);')]
        edit(types + 'void __cdecl ResizeAudioStream(void*, void*, int);', '')
        begin = source.index('int __cdecl ' + INTERNAL + '(')
        signature = source[begin:source.index('\n{', begin)]
        edit('void __cdecl ' + INTERNAL + '(const void* root, int projectedEntries, const Vec4* c, const Vec4* d, '
             'int aabbIn, int stackSize, int hitArray, int collector, int hitsOut, int maxHits);',
             HEADER + '\n' + types + signature + ';\n' + DISPATCH)
        for start, last, call in (
            ('    void* verts = tree->unk00;', 'hits, 0, 0, 0);',
             'kdDispatch(tree, aabbIn, &hits, nullptr, nullptr, 0);'),
            ('    const void* a = pQuery->unk00;', '0, p2, 0, 0);',
             'kdDispatch(pQuery, box, nullptr, visitor, nullptr, 0);'),
        ):
            begin = source.index(start)
            end = source.index(last, begin) + len(last)
            edit(source[begin:end], '    ' + call)
        begin = source.index('void __cdecl ' + FIXED + '(')
        end = source.index('\n}', begin) + 2
        edit(source[begin:end], 'int __cdecl ' + FIXED + '''(QueryObj* tree, const void* bounds, unsigned** hits, int limit)
{
    return kdDispatch(tree, bounds, nullptr, nullptr, hits, limit);
}''')
        edit('ResizeAudioStream((void*)grow->m_temp, hitArray, 4);',
             'hkArrayUtil::_reserveMore(grow->temp(), hitArray, sizeof(unsigned));')
        edit('    hkMemoryRouter* alloc = hkMemoryRouter_getInstance();',
             '    hkMemoryRouter* alloc = hkMemoryRouter::getInstancePtr();')
        edit('hkMemoryRouter* grow = hkMemoryRouter_getInstance();',
             'hkMemoryRouter* grow = hkMemoryRouter::getInstancePtr();')
        edit('hkMemoryRouter_getInstance()->m_stack.m_next.m_storage = (void*)((int)base);',
             'hkMemoryRouter::getInstancePtr()->m_stack.m_next.m_storage = base;')
        edit('alloc->m_stack.m_next.m_storage = (void*)((int)((char*)base + bytes));',
             'alloc->m_stack.m_next.m_storage = reinterpret_cast<char*>(base) + bytes;')
        edit('*(unsigned*)&id', 'primitive', 2)
        edit('if (collector)\n                        {\n                            if (collector->ReportHit(primitive))',
             '''const hkPrimitiveId primitive = id.lo | (static_cast<hkPrimitiveId>(id.hi) << 16);
                        if (collector)
                        {
                            if (collector->ReportHit(primitive))''')
        edit('copyResult(hitArray->data + hitArray->size, 1, primitive);\n                            hitArray->size++;',
             'hitArray->m_data[hitArray->m_iElementCount++] = primitive;')
        edit('hitArray->size == (int)(hitArray->capacity & 0x3fffffff)',
             'hitArray->m_iElementCount == (hitArray->m_iCapacityState & 0x3fffffff)')
        edit('unsigned short* p = &projectedEntries[n.code & 0x7fffffff].unk0e;',
             'const S00d1b4d0_Entry* entry = projectedEntries + (n.code & 0x7fffffff);')
        edit('id.lo = p[-4];', 'id.lo = entry->unk06;')
        edit('id.hi = p[0];', 'id.hi = entry->unk0e;')
        edit('                    p += 8;\n                    ++i;', '                    ++entry;\n                    ++i;')
        loads = ''.join(
            f'                    packedData.m128i_i32[{lane}] =\n'
            '                        ((const S00d1b4d0_Entry*)((const char*)p - offsetof(S00d1b4d0_Entry, unk0e)))->'
            f'word{lane};\n' for lane in range(4))
        edit(loads, '                    std::memcpy(&packedData, entry, sizeof(packedData));\n')
        return '#include <cstring>\n#include "hkArray.h"\n#include "hkKdTreeCastCollector.h"\n' + source
    return source


DISPATCH = '''static_assert(sizeof(QueryObj) == 80 && offsetof(QueryObj, unk0c) == 12);
static_assert(offsetof(QueryObj, unk1c) == 28 && offsetof(QueryObj, min) == 48 && offsetof(QueryObj, max) == 64);
static_assert(sizeof(S00d1b4d0_Node) == 8 && sizeof(S00d1b4d0_Entry) == 16);
static_assert(offsetof(S00d1b4d0_Entry, unk06) == 6 && offsetof(S00d1b4d0_Entry, unk0e) == 14);
static_assert(sizeof(hkPrimitiveId) == 4 && sizeof(hkBool) == 1);
static_assert(sizeof(S00d1b4d0_Bounds) == 32 && sizeof(S00d1b4d0_List) == 12);
static_assert(offsetof(hkMemoryRouter, m_stack) == 0 && offsetof(hkMemoryRouter, m_temp) == 12);

// D1B850/930/9B0 all pass scale, offset and the same 32-byte query prefix.
static int kdDispatch(const void* raw, const void* query, S00d1b4d0_List* list,
                      hkKdTreeCastCollector* visitor, unsigned** out, int limit) {
    const auto* tree = static_cast<const QueryObj*>(raw);
    RealVec scale, origin;
    scale.q = _mm_sub_ps(tree->max, tree->min);
    origin.q = tree->min;
    alignas(16) S00d1b4d0_Bounds box;
    std::memcpy(&box, query, sizeof(box));
    return hkKdTreeAabbQueryUtils_queryAabbInternal(
        static_cast<S00d1b4d0_Node*>(tree->unk00), reinterpret_cast<S00d1b4d0_Entry*>(tree->unk1c),
        scale, origin, &box, tree->unk0c > 0 ? tree->unk0c : 128, list, visitor, out, limit);
}'''
