"""Bind child stream time callbacks; preserve the two payload offsets and conditional invalidation."""
import re
from x64_hk_child_track import TREE, LIST_BASE, OLD_BASE, OLD, TREE_AGENT, INIT, CONVEX, ONE, SINGLE, STAGE

LIST3 = 'src/havok/physics/collide/agent3/list3/hkplistagent3.cpp'
HEADER = '#include "fnv_win32_hk_child_time.h"\n'


def port_child_time(s, path):
    if path not in (TREE, LIST_BASE, OLD_BASE, OLD, TREE_AGENT, INIT, CONVEX, ONE, SINGLE, STAGE, LIST3):
        return s

    def change(old, new='', count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def span(first, end, replacement=''):
        a = s.index(first)
        change(s[a:s.index(end, a)], replacement)

    if path == ONE:
        change('struct CollisionAgentContext;', '')
        change('extern const float DAT_01012054;', '')
        change('pMixedState->m_fFloatValue = DAT_01012054;', 'pMixedState->m_fFloatValue = -1.0f;')
        change('CollisionAgentContext& input', 'const CollisionAgentContext& input', 2)
        span('struct CollisionAgentContext\n', '// Walks the agent sectors', '''static_assert(sizeof(hkpAgent1nSector)==16 && offsetof(hkpAgent1nSector, m_uiAgentCount)==0);
static_assert(sizeof(ByteStateWithThreeIntegers)==16 && sizeof(ByteStateWithMixedNumericData)==32);
static_assert(offsetof(ByteStateWithMixedNumericData, m_fFloatValue)==12 &&
              offsetof(ByteStateWithMixedNumericData, m_vSeparatingNormal)==16);

// Only the dispatch pointer (first word) of this borrowed input is inspected.
static inline const char* childDispatcher(const CollisionAgentContext& input) {
    const char* address;
    memcpy(&address, &input, sizeof(address));
    return address;
}

''')
        change('void hkpAgent1nSector_ProcessEntries_00da3510(', 'void __cdecl hkAgent1nMachine_InvalidateTim(')
        change('*(InvalidateTimFunc*)(input.m_pCollisionDispatcher +', '*reinterpret_cast<const InvalidateTimFunc*>(childDispatcher(input) +', 2)
        change('float fb, void* holder);', 'float fb, const CollisionAgentContext& holder);')
        change('void __cdecl _hkAgent1nMachine_WarpTime(hkpAgent1nSector*** container, float fa, float fb, void** holder)',
               'void __cdecl hkAgent1nMachine_WarpTime(AgentSectorPointerArray& track, float fa, float fb, const CollisionAgentContext& holder)')
        change('hkpAgent1nSector* stream = **container;', 'hkpAgent1nSector* stream = track.m_kSectors.m_data[0];')
        change('*(Da35FuncPtr*)((char*)*holder +', '*reinterpret_cast<const Da35FuncPtr*>(childDispatcher(holder) +', 2)
        change('stream = *(hkpAgent1nSector**)((char*)*container + index);',
               'stream = track.m_kSectors.m_data[index / sizeof(void*)];')
        return HEADER + '#include <string.h>\n' + s

    old = 'hkpAgent1nSector_ProcessEntries_00da3510'
    warp = '_hkAgent1nMachine_WarpTime'
    for name in (old, warp):
        s, removed = re.subn(r'^(?:extern "C" )?void\*? (?:__cdecl )?' + name + r'\([^;\n]*\);$', '', s, flags=re.M)
        if removed > 2:
            raise ValueError(path)
    if path == OLD:
        return s

    if path == SINGLE:
        # D2D460 has a second copy in staging; the table already uses TREE_AGENT.
        span('// @fnv 0x00d2d460', 'extern unsigned char DAT_011b4284;')
        change('void __cdecl ForwardCall(int aUnused, int a2, int a3)',
               'void __cdecl InvalidateCollectionTim_00d34d60(int aUnused, int a2, int a3)')
    if path == TREE_AGENT:
        change('void __fastcall Object__hkAgent1nMachine_WarpTime_Thunk(void* self, int, int, int);')
    if path == INIT:
        change('extern "C" void __cdecl Object__hkAgent1nMachine_WarpTime_Thunk_00d34d80(void*, void*, void*);')
        change('extern "C" void __cdecl ForwardCall(void*, void*, void*);')
        change('self->m_h = &ForwardCall;', 'self->m_h = &InvalidateCollectionTim_00d34d60;')
    if path == STAGE:
        change('void __cdecl Hkplistagent3_HkAgent1nMachine_WarpTime_Thunk(void*);')
        change('void* __cdecl Runtime_ForwardCall_00da6e10(', 'void __cdecl Runtime_ForwardCall_00da6e10(', 2)
        change('return ' + old + '(b, c);', old + '(b, c);')
    if path == CONVEX:
        change('void __cdecl hkConvexListAgent3_warpTime(int, int, int);',
               'void __cdecl hkConvexListAgent3_warpTime(int, void*, float, float, const CollisionAgentContext&);')
        span('void __cdecl _FUN_00da35f0(', 'void __cdecl DispatchInputRecord(', '''// @fnv 0x00d32b40
void __cdecl hkConvexListAgent3_warpTime(int, void* object, float first, float second,
                                         const CollisionAgentContext& input)
{
    auto* data = static_cast<unsigned char*>(object);
    if (!(data[0xb] & 0x20))
        hkAgent1nMachine_WarpTime(*reinterpret_cast<AgentSectorPointerArray*>(data + 0x10), first, second, input);
}

''')

    # Keep the original callers' storage offsets. Use the same reference ABI as
    # the stream agent on all paths, including the callback-table adapters.
    if path == TREE:
        change(old + '(&m_agentTrack, (void*)&aiValue);', 'hkAgent1nMachine_InvalidateTim(m_agentTrack, aiValue);')
        change(warp + '(&m_agentTrack, a, b, (void*)&c);', 'hkAgent1nMachine_WarpTime(m_agentTrack, a, b, c);')
    else:
        inv = {LIST_BASE: ('&m_dispatcher[4]', 'arg'), OLD_BASE: ('(char*)this + 0x30', '(void*)a'),
               CONVEX: ('(void*)(pObject + 0x10)', '(void*)c'), SINGLE: ('a2', 'a3'),
               TREE_AGENT: ('b', 'c'), STAGE: ('b', 'c')}
        shift = {LIST_BASE: ('&agent->m_dispatcher[4]', 'afValue1, afValue2', 'aiValue'),
                 OLD_BASE: ('(hkMemberD337*)((char*)&self->m_kContactManifold)', 'a, b', 'c'),
                 INIT: ('b', 'afValue1, afValue2', 'e'), LIST3: ('aiArg1', 'afArg2, afArg3', 'aiArg4'),
                 TREE_AGENT: ('target', 'first, second', 'flags')}
        if path in inv:
            track, ctx = inv[path]
            change(f'{old}({track}, {ctx});',
                   f'hkAgent1nMachine_InvalidateTim(*reinterpret_cast<AgentSectorPointerArray*>({track}), '
                   f'*reinterpret_cast<const CollisionAgentContext*>({ctx}));')
        if path in shift:
            track, args, ctx = shift[path]
            change(f'{warp}({track}, {args}, {ctx});',
                   f'hkAgent1nMachine_WarpTime(*reinterpret_cast<AgentSectorPointerArray*>({track}), {args}, '
                   f'*reinterpret_cast<const CollisionAgentContext*>({ctx}));')
    return HEADER + s
