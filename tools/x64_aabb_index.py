"""Verified Win32 AABB pool lookups; leave the 16-bit node format separate."""


ROOT = 'src/havok/common/internal/collide/tree/aabbtree/'
VAR = '_gs_ehsc_nogs_noehsc_variant'
NAMES = {
    'hkaabbtree.cpp': 'tree',
    'hkaabbtree' + VAR + '.cpp': 'insert',
    'hkaabbtree' + VAR + '_rtm_variant.cpp': 'build',
    'queryutils/hkaabbtreequeryutils.cpp': 'query',
    'queryutils/hkaabbtreequeryutils_ehsc_noehsc_variant.cpp': 'nearest',
    'queryutils/hkaabbtreequeryutils' + VAR + '.cpp': 'pairs',
}


def port_aabb_index(source, path):
    header = '#include "fnv_win32_aabb_index.h"\n'
    if path == 'src/staging/blk_00d80000_o2.cpp':
        start = source.index('struct IdxStand_ {')
        stop = source.index('// @fnv 0x00d9a4c0', start)
        return source[:start] + header + source[stop:]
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
    return header + source
