"""Win32 DA4430 / DA42B0 sector lifecycle and DA6FA0 / DA6DC0 table callbacks."""
import re
from x64_hk_tree_callers import STREAM, LIST, OLD, STAGE, CONVEX
from x64_hk_agent_entries import SINGLE, INIT
from x64_hk_bvtree import TREE_AGENT
from x64_hk_transformed import ONE

TREE = STREAM.split('_gs_ehsc_')[0] + '.cpp'
LIST_BASE = LIST.replace('_rtm_variant', '')
OLD_BASE = OLD.replace('_rtm_variant', '')
HEADER = '#include "fnv_win32_hk_child_track.h"\n'


def port_child_track(s, path):
    if path not in (TREE, LIST_BASE, OLD_BASE, OLD, TREE_AGENT, INIT, CONVEX, ONE, SINGLE, STAGE):
        return s

    def change(old, new='', count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def span(start, end, new=''):
        a = s.index(start)
        change(s[a:s.index(end, a)], new)

    if path == ONE:
        span('struct BlockPoolAllocator\n', 'struct BlockPoolBlock\n')
        span('struct BlockPoolHeap :', '// Iterates over all agent entries')
        span('struct StreamAllocator :', 'struct StreamRecord')
        change('BlockPoolAllocator& alloc', 'hkMemoryAllocator& alloc', 3)
        change('hkArrayUtil__reserve(&alloc,', 'hkArrayUtil::_reserve(alloc,')
        change('ResizeAudioStream(&alloc,', 'hkArrayUtil::_reserveMore(alloc,')
        change('((StreamAllocator*)&hkMemoryRouter_getInstance().heap())->ReleaseBlock',
               'hkMemoryRouter::getInstance().heap().blockFree', 2)
        change('fullHeap().ReleaseBlock', 'hkMemoryRouter::getInstance().heap().blockFree', 2)
        change('BlockPoolHeap& heap = fullHeap();', 'hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();')
        change('heap.ReturnMemory(', 'heap.bufFree(')
        change('hkMemoryRouter_getInstance().heap()', 'hkMemoryRouter::getInstance().heap()', 7)
        change('.AllocateMemoryBlock(', '.blockAlloc(', 3)
        change('// @fnv 0x00da4430', '''static_assert(offsetof(hkMemoryRouter, m_heap)==0x10);
static_assert(sizeof(BlockPoolArrayLocalForm)==12 && offsetof(BlockPoolArrayLocalForm, m_iCapacityState)==8);
static_assert(offsetof(BlockPoolBlock, unk10)==16 && offsetof(BlockPoolBlock, unk13)==19 &&
              offsetof(BlockPoolBlock, unk14)==20 && offsetof(BlockPoolBlock, unk18)==24);
// @fnv 0x00da4430''')
        change('// @fnv 0x00da42b0', '''static_assert(offsetof(S_00da40e0_Dispatcher, m_kAgent3FunctionTable)==0x16b4);
static_assert(sizeof(S_00da40e0_Agent3Funcs)==0x50 &&
              offsetof(S_00da40e0_Agent3Funcs, m_pAgent3DestroyFuncs)==0);
static_assert(offsetof(S_00da40e0_Entry, m_ucNnTrackType)==1 && offsetof(S_00da40e0_Entry, m_iElementCount)==3);
// @fnv 0x00da42b0''')
        return HEADER + '#include "hkMemoryRouter.h"\n#include "hkArray.h"\n' + s

    for name, units in [('Create', (TREE, OLD_BASE, OLD, CONVEX, SINGLE, STAGE)),
                        ('Destroy', (TREE, LIST_BASE, OLD_BASE, OLD, CONVEX, STAGE))]:
        if path in units:
            pattern = r'^(?:extern (?:\"C\" )?)?void (?:__cdecl )?hkAgent1nMachine_' + name + r'\([^;\n]*\);$'
            s, n = re.subn(pattern, '', s, flags=re.M)
            if n != (2 if path == CONVEX and name == 'Destroy' else 1):
                raise ValueError((path, name, n))

    def create(dst, guard):
        change(f'hkAgent1nMachine_Create({dst});', f'''static_assert({guard});
    ::hkAgent1nMachine_Create(reinterpret_cast<BlockPoolArrayLocalForm*>({dst}));''')

    def destroy(dst, dispatcher, mgr, owner, guard):
        change(f'hkAgent1nMachine_Destroy({dst}, {dispatcher}, {mgr}, {owner});',
               f'''static_assert({guard});
    ::hkAgent1nMachine_Destroy(reinterpret_cast<BlockPoolArrayLocalForm*>({dst}),
        reinterpret_cast<S_00da40e0_Dispatcher*>({dispatcher}),
        reinterpret_cast<S_00da40e0_ContactMgr*>({mgr}),
        *reinterpret_cast<S_00da40e0_ConstraintOwner*>({owner}));''')

    if path == TREE:
        create('pBlockPool', 'offsetof(hkpBvTreeStreamAgent, m_agentTrack)==0x30 && sizeof(self->m_agentTrack)==12')
        destroy('&m_agentTrack', '(int)m_dispatcher', '(int)m_contactMgr', '(int)&info',
                'offsetof(hkpBvTreeStreamAgent, m_dispatcher)==12 && offsetof(hkpBvTreeStreamAgent, m_contactMgr)==8')
    if path == LIST_BASE:
        destroy('&agent->m_dispatcher[4]', '*(int*)agent->m_dispatcher', '(int)agent->m_contactMgr', 'aiValue',
                'offsetof(hkpListAgent, m_dispatcher)==12 && sizeof(agent->m_dispatcher)==16')
    if path == SINGLE:
        create('data', 'offsetof(FUN_00d36b20_Class, unk10)==16 && sizeof(FUN_00d36b20_Class)==28')
    if path == OLD_BASE:
        track = '(char*)&self->m_kContactManifold'
        guard = 'offsetof(hkpConvexListAgent, m_kContactManifold)==48 && offsetof(hkpConvexListAgent, m_contactMgr)==8'
        create('(' + track + ')', guard)
        for dst, owner in ((track, 'a'), ('(' + track + ')', '(int)input')):
            destroy(dst, '*(int*)((char*)self + 0x80)', '(int)self->m_contactMgr', owner, guard)
    if path == OLD:
        destroy('&contact30', 'state80', 'collidable08', '(int)input',
                'offsetof(ContactAgent, contact30)==48 && offsetof(ContactAgent, state80)==128')
    if path == CONVEX:
        change('    int m_data;', '    int m_data[3];')
        destroy('&shape->m_data', 'collector', 'input', 'output',
                'offsetof(ConvexListAgentRecord, m_data)==16 && sizeof(shape->m_data)==12')
        guard = 'offsetof(Agent, state)+offsetof(StateRecord, cache)==16 && sizeof(Cache)==12'
        create('&agentData->state.cache', guard)
        destroy('&agentData->state.cache', 'context->input->unk00', 'context->manager', 'output->owner', guard)
    if path in (TREE_AGENT, INIT, STAGE):
        for name in ('InitAndReturnTail', 'Object_HkAgent1nMachine_Destroy_Thunk'):
            s, n = re.subn(r'^(?:extern "C" )?void\*? __cdecl ' + name + r'\([^;\n]*\);$', '', s, flags=re.M)
            if n != 1:
                raise ValueError((path, name, n))
    if path == STAGE:
        create('apStruct', 'sizeof(void*)==4')
        destroy('arg2', 'arg5', 'arg3', 'arg4', 'sizeof(void*)==4')
    return HEADER + s
