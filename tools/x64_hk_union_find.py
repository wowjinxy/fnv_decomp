"""Win32: use one two-word union-find for island connectivity and splitting."""

WORLD = 'src/havok/physics/dynamics/world/'
ISLAND = WORLD + 'hkpsimulationisland.cpp'
MEMORY = WORLD + 'util/hkpworldmemoryutil.cpp'
OPS = WORLD + 'util/hkpworldoperationutil.cpp'
SPLIT = WORLD + 'util/hkpworldoperationutil_rtm_variant.cpp'
GROUPS = 'src/staging/blk_00d20000_o2.cpp'
HEADER = '#include "fnv_win32_hk_union_find.h"\n'


def port_union_find(s, path):
    def span(start, end, count, new=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        if s[a:b].count('// @fnv ') != count:
            raise ValueError(f'{path}: boundary changed at {start}')
        s = s[:a] + new + s[b:]

    if path == 'include/hkpSimulationIsland.h':
        old = 'bool CheckIslandConnectivity(IncompleteClassType& checkConnectivityOut);'
        assert s.count(old) == 1
        return s.replace(old, 'bool isFullyConnected(class hkUnionFind& groups);\n    bool isFullyConnected();')
    if path == MEMORY:
        s = s.replace('    bool hkpSimulationIsland_isFullyConnected();', '')
        return '#include "hkpSimulationIsland.h"\n' + s.replace(
            'node->hkpSimulationIsland_isFullyConnected()', 'reinterpret_cast<hkpSimulationIsland*>(node)->isFullyConnected()')
    if path == ISLAND:
        span('struct D077D0MemoryRouter', 'struct GlobalObjectO2_00d472a0', 1)
        # D07210 still uses the entity, action and array views below.
        span('struct S_00d074c0_FixedArray', 'namespace fnvc_adapt {', 1)
        # Supply the pointer-array destructors used by D07830. Bringing in
        # hkpEntity.h here would change its local struct-tag decoration.
        return '#include "fnv_win32_hk_byte_array.inl"\n' + s
    if path == GROUPS:
        span('struct FUN_00d27f70 {', 'struct FUN_00d27ff0_class', 1,
             '#include "fnv_win32_hk_union_find.inl"\n\n')
        span('struct D28030FixedArray {', 'struct hkMemAllocStub', 3,
             'inline void* __cdecl operator new(size_t, void* p) { return p; }\n'
             'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();\n')
        span('// The parent-array reference at +0 identifies hkUnionFind;', 'extern int DAT_010ce81c;', 1)
        span('struct S00d281b0_Alloc {', 'struct FUN_00d2acf0_base', 1)
        return s
    if path == OPS:
        # D282C0 reads only *map. Its output, unlike the map, may grow.
        span('struct IndexRemap\n', '// Remaps each entry of the index array', 0,
             '}  // namespace fnv_00d282c0\n\n')
        span('void IndexRemap::hkUnionFind_reindex(', '    for (int i = 0; i < m_iIndexCount;', 0,
             '''void hkUnionFind::reindex(int* const* rindex, int numNewGroups, hkArrayBase<int>& elementsPerGroup)
{
    using namespace fnv_00d282c0;
''')
        s = s.replace('SetSizeAndGrow(hkArray<int>& a, int n)', 'SetSizeAndGrow(hkArrayBase<int>& a, int n)')
        s = s.replace('rindex.m_data[', '(*rindex)[')
        span('}  // namespace fnv_00d282c0\n\ninline void* operator new', 'inline void* operator new', 0)
        span('struct Cb4890_IntArray\n', 'struct Cb4890_CharArray', 0)
        span('struct Cb4890_RemapTable\n', 'template <class T> __forceinline T Cb4890_max2', 0)
        s = s.replace('Cb4890_IntArray*', 'hkArrayBase<int>*').replace('Cb4890_RemapTable*', 'hkUnionFind*')
        s = s.replace('->m_entries->m_data[', '->indices()[')
        s = s.replace('(Cb4890_Stack*)hkMemoryRouter_getInstance()', '(Cb4890_Stack*)&hkMemoryRouter::getInstance().m_stack')
        s = s.replace('entities->hkUnionFind_reindex(used, k, groupsSizes);',
                      'entities->reindex(&used.m_p, k, *groupsSizes);')
        s = s.replace('->hkUnionFind_reindex(map, pos, groupsSizes);', '->reindex(&map.m_p, pos, *groupsSizes);')
        return HEADER + s
    if path == SPLIT:
        span('struct SplitIsland_Obj38\n', 'struct SplitIsland_H44;', 0,
             '''struct SplitIsland_L60 : hkArrayBase<int>
{
    int data[32];
};
static_assert(sizeof(SplitIsland_L60) == 0x8c);
''')
        s = s.replace('    SplitIsland_Obj38 sel;\n', '')
        s = s.replace('sel.FUN_00d27f70((int*)&cand.data, (*(SplitIsland_Vec48*)&currentIsland->entities).cnt);',
                      'hkUnionFind sel(&cand.data, currentIsland->entities.count);')
        s = s.replace('CheckIslandConnectivity((IncompleteClassType&)sel)', 'isFullyConnected(sel)')
        s = s.replace('SplitIsland_Obj38& find', 'hkUnionFind& find').replace('(*find.f00)', 'find.indices()')
        for old, new in [('f00', 'm_data'), ('f04', 'm_iElementCount'), ('f08', 'm_iCapacityState')]:
            s = s.replace('groups.' + old, 'groups.' + new).replace('sizes.' + old, 'sizes.' + new)
        s = s.replace('sel.RemapIndices(&groups)', 'sel.assignGroups(groups)')
        s = s.replace('sel.MoveLargestToFirst(&groups)', 'sel.moveBiggestGroupToIndexZero(groups)')
        for name in ('active', 'mark'):
            s = s.replace('find.hkUnionFind_reindex((int*)&' + name + '.data, outputs, &sizes);',
                          'find.reindex(&' + name + '.data, outputs, sizes);')
        # The split unit already uses the shared hkpEntity/hkpWorld types.
        return HEADER + s + '\n#include "fnv_win32_hk_connectivity.inl"\n'
    return s
