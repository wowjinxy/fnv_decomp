"""Use the PC island split interface for world, memory and CPU job callers."""

from x64_hk_union_find import ISLAND, MEMORY, OPS, SPLIT, WORLD

JOB = WORLD + 'simulation/multithreaded/cpu/hkpcpusplitsimulationislandjob.cpp'
DISPATCH = 'src/staging/blk_00d80000_o2.cpp'
HEADER = '#include "fnv_win32_hk_island_split.h"\n'


def port_island_split(s, path):
    def replace(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: expected one {old}')
        s = s.replace(old, new)

    def span(first, after, new=''):
        a = s.index(first)
        b = s.index(after, a)
        assert '// @fnv ' not in s[a:b]
        replace(s[a:b], new)

    if path == ISLAND:
        # D07120 is a bare ret. Keep the island receiver in ECX at all four calls.
        start = s.index('// 0x00d07120  bare ret')
        end = s.index('// SaveIsland', start)
        body = s[start:end]
        assert body.count('// @fnv ') == 1 and 'void nullsub_10()\n{}' in body
        return s[:start] + s[end:] + '\n#include "hkpSimulationIsland.h"\n' + body.replace(
            'void nullsub_10()', 'void hkpSimulationIsland::nullsub_10()')
    if path == JOB:
        span('struct D942F0Array', '// @fnv 0x00d942f0')
        replace('void __cdecl ClearFlagsAndMarkDirty(D942F0Island* island, void* context)',
                'void __cdecl hkCpuSplitSimulationIslandJobImpl(hkpSimulationIsland* island, '
                'hkArrayNative<hkpSimulationIsland*>* context)')
        replace('island->m_flags &= ~3;', 'island->flags25 &= 0xfc;')
        replace('D942F0Array entities;', 'hkArrayNative<hkpEntity*> entities{nullptr, 0, 0x80000000u};')
        replace('island->markDirty();', 'island->nullsub_10();')
        return HEADER + '#include "hkpSimulationIsland.h"\n' + s
    if path == DISPATCH:
        replace('void __cdecl ClearFlagsAndMarkDirty(int a, char* b);',
                'static_assert(offsetof(Arg_00d94340, m_iA) == 0x14);\n'
                'static_assert(offsetof(Arg_00d94340, m_pcB) == 0x18);')
        replace('ClearFlagsAndMarkDirty(jobInOut->m_iA, jobInOut->m_pcB + 0x5c);',
                '::hkCpuSplitSimulationIslandJobImpl(reinterpret_cast<hkpSimulationIsland*>(jobInOut->m_iA),\n'
                '        reinterpret_cast<hkArrayNative<hkpSimulationIsland*>*>(jobInOut->m_pcB + 0x5c));')
        return HEADER + s
    if path == MEMORY:
        replace('void __cdecl PropagateStateToChildren(S_00d01bc0_Owner* owner, S_00d01bc0_Node* currentIsland);', '')
        replace('PropagateStateToChildren(world, node);',
                'PropagateStateToChildren(reinterpret_cast<hkpWorld*>(world), reinterpret_cast<hkpSimulationIsland*>(node));')
        return HEADER + s
    if path == OPS:
        span('struct IslandList\n', 'void __cdecl hkpWorldOperationUtil_markIslandInactive(hkpWorld* object,',
             'using IslandList = hkArrayNative<hkpSimulationIsland*>;\n')
        replace('list->items[currentIndex]', 'list->data[currentIndex]')
        replace('splitSimulationIsland(node, object, list, 0);', 'splitSimulationIsland(node, object, list, nullptr);')
        return HEADER + s
    if path == SPLIT:
        replace('void __cdecl hkpWorldOperationUtil_splitSimulationIsland(hkpSimulationIsland* data, Object* object, IslandList* list, int value);', '')
        span('    __forceinline void SplitIsland_compact()', 'struct SplitIsland_L60', '};\n')
        span('struct SplitIsland_Arg1\n', 'void SplitIslandAgents(', '''#include "fnv_win32_hk_split_storage.inl"
static_assert(offsetof(hkpWorld, m_fixedIsland) == 0x20);
static_assert(offsetof(hkpWorld, m_activeSimulationIslands) == 0x28);
static_assert(offsetof(hkpWorld, m_inactiveSimulationIslands) == 0x34);
static_assert(offsetof(hkpWorld, m_minDesiredIslandSize) == 0xb4);
static_assert(offsetof(hkpWorld, m_wantDeactivation) == 0xd5);
static_assert(offsetof(hkpWorld, solver) + offsetof(FnvWorld::Solver, inactive0) == 0x305);
static_assert(offsetof(hkpWorld, solver) + offsetof(FnvWorld::Solver, inactive1) == 0x306);
static_assert(offsetof(hkpSimulationIsland, m_pOwningWorld) == 0x18);
static_assert(offsetof(hkpSimulationIsland, unk24) == 0x24);
static_assert(offsetof(hkpSimulationIsland, flags25) == 0x25);
static_assert(offsetof(hkpSimulationIsland, flags26) == 0x26);
static_assert(offsetof(hkpSimulationIsland, entities) == 0x48);
static_assert(offsetof(hkpSimulationIsland, sectors) == 0x5c);
static_assert(offsetof(SplitIsland_Node2, fA8) == 0xa8);
static_assert(offsetof(SplitIsland_Node2, fAC) == 0xac);
static_assert(offsetof(SplitIsland_Node2, fB0) == 0xb0);
static_assert(offsetof(SplitIsland_Node2, fCC) == 0xcc);
static_assert(offsetof(SplitIsland_Node2, fEA) == 0xea);
static_assert(offsetof(SplitIsland_Node2, fEC) == 0xec);
static_assert(sizeof(SplitIsland_Sub30) == 0x30);
''')
        s = s.replace('SplitIsland_Arg1*', 'hkpWorld*').replace('reinterpret_cast<hkpWorld*>(a1)', 'a1')
        s = s.replace('->fD5', '->m_wantDeactivation').replace('a1->fB4', 'a1->m_minDesiredIslandSize')
        s = s.replace('world->fB4', 'static_cast<int>(world->m_minDesiredIslandSize)')
        s = s.replace('world->f305', 'world->solver.inactive0').replace('world->f306', 'world->solver.inactive1')
        replace('int savedA1f20 = a1->f20;', 'int savedA1f20 = reinterpret_cast<int>(a1->m_fixedIsland);')
        replace('SplitIsland_Arg2Vec* newIslandsOut, void* oldEntitiesOut',
                'hkArrayNative<hkpSimulationIsland*>* newIslandsOut, hkArrayNative<hkpEntity*>* oldEntitiesOut')
        replace('newIslandsOut->cnt', 'newIslandsOut->count')
        replace('((SplitIsland_Vec48*)newIslandsOut)->SplitIsland_append((int)no);',
                '''if (newIslandsOut->count == int(newIslandsOut->capRaw & 0x3fffffff))
                    hkArrayUtil::_reserveMore(hkMemoryRouter::getInstance().heap(), newIslandsOut, sizeof(no));
                newIslandsOut->data[newIslandsOut->count++] = no;''')
        span('if ((bool)oldEntitiesOut)', 'for (int k = 0; k < j; ++k)',
             'FnvAgent::prepareEntitySplit(currentIsland->entities, oldEntitiesOut, kIter);\n                ')
        replace('a1->unlockIslandConstraints(currentIsland);',
                'a1->unlockIslandConstraints(currentIsland);\n                FnvAgent::compactSplitSectors(*currentIsland);')
        return HEADER + s
    return s
