"""Verified Win32 AABB pool lookups; leave the 16-bit node format separate."""
import hashlib


ROOT = 'src/havok/common/internal/collide/tree/aabbtree/'
VAR = '_gs_ehsc_nogs_noehsc_variant'
NAMES = {
    'hkaabbtree.cpp': 'tree',
    'hkaabbtree' + VAR + '.cpp': 'insert',
    'hkaabbtree' + VAR + '_rtm_variant.cpp': 'build',
    'queryutils/hkaabbtreequeryutils.cpp': 'query',
    'queryutils/hkaabbtreequeryutils_ehsc_noehsc_variant.cpp': 'nearest',
    'queryutils/hkaabbtreequeryutils' + VAR + '.cpp': 'pairs',
    'queryutils/hkaabbtreequeryutils_gs_nogs_variant.cpp': 'forward',
}


def _query_wrappers(source):
    # DF68C0/DF68DC pass the address of one local output cursor. The
    # wrappers return the count written, not the updated cursor.
    def edit(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError('Review AABB query wrapper: ' + old)
        source = source.replace(old, new)

    short = 'hkAabbTreeQueryUtils_hkAabbTreeData_hkAabbTreeAabb16_unsigned_short_queryAabb'
    full = short.replace('Aabb16_', 'Aabb_')
    edit('extern int __cdecl Object_CollectAABBTreeHits(void*, int, int, int, int, int);', '', 2)
    edit('int __cdecl Object_CollectAABBTreeHits(void* a, void* b, int c, int d, void* e, void* f);', '')
    edit('// @fnv 0x00d1d4a0', '''class QueryTree16;
struct AabbCollector;
int __cdecl Object_CollectAABBTreeHits(const QueryTree16*, const hkAabb&, AabbCollector*,
                                     hkArray<void*>*, void***, int);
// @fnv 0x00d1d4a0''')
    edit('Object_CollectAABBTreeHits(arg0, arg1, 0, arg2, 0, 0);',
         '''Object_CollectAABBTreeHits(static_cast<QueryTree16*>(arg0),
        *reinterpret_cast<const hkAabb*>(arg1), nullptr, reinterpret_cast<hkArray<void*>*>(arg2), nullptr, 0);''')
    edit('Object_CollectAABBTreeHits(arg0, arg1, arg2, 0, 0, 0);',
         '''Object_CollectAABBTreeHits(static_cast<QueryTree16*>(arg0),
        *reinterpret_cast<const hkAabb*>(arg1), reinterpret_cast<AabbCollector*>(arg2), nullptr, nullptr, 0);''')
    edit('Object_CollectAABBTreeHits(a, apArg2, 0, 0, apArg5, apArg6);',
         '''Object_CollectAABBTreeHits(static_cast<QueryTree16*>(a), *static_cast<const hkAabb*>(apArg2),
        nullptr, nullptr, static_cast<void***>(apArg5), reinterpret_cast<int>(apArg6));''')
    edit('extern "C" void* __cdecl hkAabb_QueryAllIfTreePresent(void* p, int a, int b, int c, int d, int e);',
         '''struct TreeD1C;
class CollectorD1C;
struct hkArrayIntD1CLocalForm;
int __cdecl hkAabb_QueryAllIfTreePresent(TreeD1C*, const hkAabb&, CollectorD1C*, hkArrayIntD1CLocalForm*, int**, int);''')
    edit('extern "C" void* __cdecl ' + full + '(void* p, int aiArg1, int aiArg4, int aiArg5)',
         'extern "C" int __cdecl ' + full + '(TreeD1C* p, const hkAabb* box, int** cursor, int limit)')
    edit('return hkAabb_QueryAllIfTreePresent(p, aiArg1, 0, 0, aiArg4, aiArg5);',
         'return hkAabb_QueryAllIfTreePresent(p, *box, nullptr, nullptr, cursor, limit);')
    for name in (short, full):
        edit('int ' + name + '(int a, Inner* b, int* c, int d);', '')
    edit('    int* rem = (int*)(&jobQueue + 1);', '''    static_assert(sizeof(hkAabb) == 0x20 && offsetof(Inner, m_28) == 0x28);
    int cursor;
    int* rem = &cursor;''')
    edit('            *rem = initial;', '''            *rem = initial;
            hkAabb box;
            std::memcpy(&box, in, sizeof(box));''')
    edit('int r = ' + full + '(pFrame->m_20, in, rem, iCount);',
         'int* out = reinterpret_cast<int*>(cursor);\n                int r = ' + full +
         '(reinterpret_cast<TreeD1C*>(pFrame->m_20), &box, &out, iCount);\n                cursor = reinterpret_cast<int>(out);')
    edit('int r = ' + short + '(pFrame->m_24, in, rem, iCount);',
         'void** out = reinterpret_cast<void**>(cursor);\n                int r = ' + short +
         '(reinterpret_cast<void*>(pFrame->m_24), &box, &out, reinterpret_cast<void*>(iCount));\n                cursor = reinterpret_cast<int>(out);')
    return '#include <cstring>\n' + source


def _query_stack(source, part):
    # D1D540/D1D570 are owned by queryutils.cpp. Three variants copied
    # their bodies along with the skeleton but have no records for them.
    if part != 'query':
        for address, digest in (
            ('d1d540', '33bfad8ef4b6ba8ee6494dfc2a0f13d1cf2e136fefa90119668e908cb93b668c'),
            ('d1d570', 'a4c0bfd45451eb7c225b2fa8b8c8b2cc4ce7da819565c5283a43d8731854332a'),
        ):
            start = source.index('// @fnv 0x00' + address)
            stop = source.index('\n}', start) + 2
            if hashlib.sha256(source[start:stop].encode('latin1')).hexdigest() != digest:
                raise ValueError('Review copied AABB wrapper ' + address)
            source = source[:start] + source[stop:]
    if part == 'forward':
        return source
    if part == 'query':
        source = _query_wrappers(source)
        source = source.replace('hkMemoryRouter* hkMemoryRouter_getInstance();', '')
        source = source.replace('void ResizeAudioStream(hkMemoryAllocator& mem, void* array, int sizeElem);', '')
        source = source.replace('void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);', '')
        source = source.replace('hkArrayUtil__reserve(&alloc,', 'hkArrayUtil::_reserve(alloc,')
    else:
        start = source.index('struct S_00d1bcb0_Allocator\n')
        end = source.index('struct S_00d1bcb0_Entry\n', start)
        source = source[:start] + '#include "hkMemoryRouter.h"\n' + source[end:]
        if part == 'pairs':
            start = source.index('struct HkAllocator\n')
            end = source.index('// src: XBOX_PDB (hkInplaceArray', start)
            source = source[:start] + source[end:]
            source = source.replace('S_00d1bcb0_Router* router = hkMemoryRouter_getInstance();',
                                    'hkMemoryRouter* router = hkMemoryRouter::getInstancePtr();')
            source = source.replace('S_00d1bcb0_Allocator* alloc = router->m_pStreamAllocator;',
                                    'hkMemoryAllocator& alloc = router->heap();')
            source = source.replace('HkAllocator* alloc = (HkAllocator*)router->m_pStreamAllocator;',
                                    'hkMemoryAllocator& alloc = router->heap();')
            source = source.replace('hkArrayUtil__reserve(alloc,', 'hkArrayUtil::_reserve(alloc,')
            source = source.replace('alloc->ReturnMemory(', 'alloc.bufFree(')
        else:
            # 010CD664: D1BAB0 is scalar deletion, +4 is the pure virtual
            # leaf callback. Concrete mesh collector: E22DB0 and E221E0.
            start = source.index('struct AabbQ\n')
            stop = source.index('struct TreeNodeArray\n', start)
            source = source[:start] + '#include "fnv_win32_closest.h"\n' + source[stop:]
            start = source.index('struct ClosestCollector\n')
            stop = source.index('\n};', start) + 3
            source = source[:start] + source[stop:]
            start = source.index('struct HeapAllocator\n')
            end = source.index('template <class T> __forceinline void hkConstructWithCopy', start)
            source = source[:start] + source[end:]
            source = source.replace('reinterpret_cast<HeapAllocator&>(alloc).ReturnMemory(', 'alloc.bufFree(')
            source = source.replace('float maxDist = DAT_0104da48;', 'float maxDist = 3.402820018375656e+38f;')
            source = source.replace('extern float DAT_0104da48;', '')
        source = source.replace('S_00d1bcb0_Allocator& alloc', 'hkMemoryAllocator& alloc')
    source = source.replace('ResizeAudioStream(alloc,', 'hkArrayUtil::_reserveMore(alloc,')
    source = source.replace('hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstancePtr()->heap()')
    if any(old in source for old in ('S_00d1bcb0_Allocator', 'ResizeAudioStream', 'hkArrayUtil__reserve',
                                     'm_pStreamAllocator', 'hkMemoryRouter_getInstance')):
        raise ValueError('Unreviewed AABB allocator use')
    return source


def port_aabb_index(source, path):
    header = '#include "fnv_win32_aabb_index.h"\n'
    if path == 'src/staging/blk_00d80000_o2.cpp':
        start = source.index('struct IdxStand_ {')
        stop = source.index('// @fnv 0x00d9a4c0', start)
        compact = source.index('struct FUN_00d9a4d0_Class {', stop)
        body = source.index('// @fnv 0x00d9a4d0', compact)
        return source[:start] + header + source[stop:compact] + source[body:]
    if path == 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp':
        part = 'split'
    elif path.startswith(ROOT) and path[len(ROOT):] in NAMES:
        part = NAMES[path[len(ROOT):]]
    else:
        return source

    def replace(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review D9A4C0: {path} {old}')
        source = source.replace(old, new)

    def getter(view, signature, count=1, method='ComputeValue_00d9a4c0', index='int'):
        replace(signature, f'IdxStand_ nodes; {view}* {method}({index} i) {{ return nodes.nodeAt<{view}>(i); }}', count)

    if part == 'tree':
        getter('D9C360Node', 'D9C360Node* get(int index);', method='get')
        getter('S_00d9af30_Node', '''S_00d9af30_Node* m_pData;
    S_00d9af30_Node* __thiscall ComputeValue_00d9a4c0(int);''')
        getter('Block32', 'Block32* __thiscall ComputeValue_00d9a4c0(int key);')
    if part == 'build':
        getter('BuildTreeNode', '__declspec(noalias) BuildTreeNode* ComputeValue_00d9a4c0(int index);')
    if part in ('insert', 'build', 'query', 'nearest'):
        getter('TreeNode', 'TreeNode* ComputeValue_00d9a4c0(int index);', 2 if part == 'query' else 1)
    if part in ('insert', 'build'):
        getter('S00d9b240_Node', 'S00d9b240_Node* ComputeValue_00d9a4c0(int);')
        replace('struct Sub {\n    int unk00;\n    int unk04;\n    int* m_pStackBuffer;',
                'struct Sub {\n    IdxStand_ nodes;\n    int unk04;\n    int* m_pStackBuffer;')
        replace('Rec* at(int idx);', 'Rec* at(int idx) { return nodes.nodeAt<Rec>(idx); }')
    if part == 'query':
        getter('DNode', 'DNode* ComputeValue_00d9a4c0(int id);')
    if part == 'pairs':
        getter('Node', 'Node* m_data;\n    Node* ComputeValue_00d9a4c0(unsigned int index);', index='unsigned')
    if part == 'split':
        getter('SplitMapEntry', 'SplitMapEntry* ComputeValue_00d9a4c0(int);')
        start = source.index('struct SplitHull {')
        stop = source.index('\n};', start) + 3
        source = source[:stop] + '''
static_assert(offsetof(SplitHull, map5c) == 0x5c && offsetof(SplitMapEntry, triangle) == 0x20);
''' + source[stop:]
    if part == 'nearest':
        # D1DCAB and D1DCBD take aligned copies, not pointers into a
        # possibly packed vector view. D1BAD0 reads only the XYZ lanes.
        replace('float __cdecl Runtime_ComputeValues_00d1bad0(const AabbQ* aabb, const hkVector4* point);',
                '''static_assert(offsetof(AabbTree, m_kNodeCollection) == 0x1c);
static_assert(offsetof(AabbTree, m_pTreeNode) == 0x10 && offsetof(TreeNode, m_flags) == 0x28);
float __cdecl Runtime_ComputeValues_00d1bad0(float* bounds, float* point);
static float distanceToBox(const AabbQ& box, const hkVector4& point) {
    static_assert(sizeof(AabbQ) == 32 && sizeof(hkVector4) == 16);
    alignas(16) float b[8], p[4];
    std::memcpy(b, &box, sizeof(b));
    std::memcpy(p, &point, sizeof(p));
    return Runtime_ComputeValues_00d1bad0(b, p);
}''')
        for i in ('0', '1'):
            replace(f'Runtime_ComputeValues_00d1bad0(&a{i}, &point)', f'distanceToBox(a{i}, point)')
        header += '#include <cstring>\n'
    if part in ('query', 'nearest', 'pairs', 'forward'):
        # D1BB40 is the other 48-byte pool accessor, with a ushort index.
        replace('struct FUN_00d1bb40_Class\n{', 'struct FUN_00d1bb40_Class\n{\n    int* base;')
        if part == 'query':
            replace('return *reinterpret_cast<int**>(this) + index * 12;', 'return base + index * 12;')
            replace('NodesSV_1cc50 m_kNodeCollection;', 'FUN_00d1bb40_Class m_kNodeCollection;')
            replace('((NodeMgrSV*)&m_kNodeManager)->', 'const_cast<FUN_00d1bb40_Class&>(m_kNodeManager).')
            for tag in ('NodesSV_1cc50', 'NodeMgrSV'):
                replace('struct ' + tag + '\n{\n    int* GetElementAddress_00d1bb40(unsigned short index);\n};', '')
            for view, old, const in (
                ('Node16', 'int unk00;\n    const Node16* GetEntryOffset(unsigned short idx) const;', 'const '),
                ('hkpCompressedNode', 'hkpCompressedNode* m_data;\n    const hkpCompressedNode* GetEntryOffset(unsigned short index);', 'const '),
                ('QueryNode', 'QueryNode* GetEntryOffset(unsigned short idx);\n    int m_kNodeCollection;', ''),
            ):
                qual = ' const' if view == 'Node16' else ''
                replace(old, f'''mutable FUN_00d9a4d0_Class nodes;
    {const}{view}* GetEntryOffset(unsigned short idx){qual} {{
        static_assert(sizeof({view}) == 20);
        return reinterpret_cast<{view}*>(nodes.GetEntryOffset(idx));
    }}''')
        source = _query_stack(source, part)
    return header + source
