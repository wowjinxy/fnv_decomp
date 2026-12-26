"""Route the six Win32 DA48E0 calls to DA3F90, not the two-container DA40E0."""
import re
from x64_hk_child_time import TREE, LIST_BASE, OLD_BASE, TREE_AGENT, CONVEX, LIST3, ONE, STAGE

PAIR = 'src/havok/physics/collide/agent3/collectioncollection3/hkpcollectioncollectionagent3.cpp'
NAME = 'hkAgent1nMachine_UpdateShapeCollectionFilter'
CALLS = {
    TREE: ('&self->m_agentTrack', '&args', 'ArgPack', 'm_0C', 'm_18'),
    LIST_BASE: ('&agent->m_dispatcher[4]', '&s', 'CallArgs', 'unk0C', 'unk18'),
    OLD_BASE: ('ownerField', 'local', 'D338e0Local', 'field0C', 'field18'),
    TREE_AGENT: ('p2', '&callBuf', 'CallBuf', 'unk0c', 'unk18'),
    CONVEX: ('&agentData->field_10', '&j', 'EventData', 'm0c', 'm18'),
    LIST3: ('context', '&input', 'DA6E60Input', 'm_iType', 'm_unk18'),
}


def port_child_filter(s, path):
    if path not in CALLS and path not in (ONE, STAGE, PAIR):
        return s

    def change(old, new=''):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    header = '#include "fnv_win32_hk_child_filter.h"\n'
    if path == STAGE:
        change('void __cdecl hkAgent1nMachine_VisitAllAgents(int agentTrack, int vin, void* visitor);')
        change('void __cdecl ProcessCollisionEntry();')
        change('void __cdecl Object_HkAgent1nMachine_VisitAllAgents_Thunk(int a, int b)',
               'void __cdecl hkAgentNmMachine_UpdateShapeCollectionFilter(BlockPoolArrayLocalForm* a, const void* b)')
        change('reinterpret_cast<void*>(&ProcessCollisionEntry)', 'ProcessCollisionEntry')
        return header + s
    if path == PAIR:
        change('extern "C" void __cdecl Object_HkAgent1nMachine_VisitAllAgents_Thunk(void*, void*);')
        change('Object_HkAgent1nMachine_VisitAllAgents_Thunk(agentData, &s);',
               '''static_assert(sizeof(Local)==32 && offsetof(Local, f2)==8 && offsetof(Local, f6)==24);
    hkAgentNmMachine_UpdateShapeCollectionFilter(static_cast<BlockPoolArrayLocalForm*>(agentData), &s);''')
        return header + s
    if path in CALLS:
        decl, = re.findall(r'^(?:extern "C" )?void __cdecl ' + NAME + r'\([^\n;]+\);$', s, re.M)
        change(decl)
        track, arg, pack, container, owner = CALLS[path]
        change(f'{NAME}({track}, {arg});', f'''static_assert(sizeof({pack})==32 && offsetof({pack}, {container})==12 &&
                  offsetof({pack}, {owner})==24);
    ::{NAME}(reinterpret_cast<BlockPoolArrayLocalForm*>({track}), {arg});''')
        return header + s

    change('void ProcessEntryPair();\nvoid hkAgent1nMachine_VisitAllAgents(int, int, void*);',
           '''struct S_00da40e0_Input;
struct S_00da40e0_Entry;
struct S_00da40e0_AgentData;
S_00da40e0_Entry* __cdecl ProcessEntryPair(const S_00da40e0_Input&, S_00da40e0_Entry*, S_00da40e0_AgentData*);
''')
    change('void hkAgent1nMachine_UpdateShapeCollectionFilter(int b, int a)',
           'void __cdecl hkAgent1nMachine_UpdateShapeCollectionFilter(BlockPoolArrayLocalForm* b, const void* a)')
    change('hkAgent1nMachine_VisitAllAgents(b, a, (void*)&ProcessEntryPair);',
           'hkAgent1nMachine_VisitAllAgents(b, a, ProcessEntryPair);')
    change('void __cdecl hkMemUtil_memMove(void*, const void*, unsigned int);')
    change('typedef unsigned char*(__cdecl* StreamTransform)(void*, unsigned char*, unsigned char*);')
    change('void hkAgent1nMachine_VisitAllAgents(int agentTrack, int vin, void* visitor)\n'
           '{\n    BlockPoolArrayLocalForm* blocks = (BlockPoolArrayLocalForm*)agentTrack;',
           '''void __cdecl hkAgent1nMachine_VisitAllAgents(BlockPoolArrayLocalForm* blocks, const void* vin, ChildVisitor visitor)
{
    static_assert(sizeof(S_00da40e0_Input)==28 && offsetof(S_00da40e0_Input, m_pRayCastInput)==16);
    static_assert(sizeof(S_00da40e0_FilterHolder)==12 && offsetof(S_00da40e0_Agent3Funcs, m_pUpdateFilterFunc)==20);''')
    change(s[s.index('struct StreamHeader\n'):s.index('__forceinline static void streamCopy')],
           'struct StreamHeader { S_00da40e0_Input input; unsigned int padding; };\n'
           'static_assert(sizeof(StreamHeader)==32);\n')
    change('memcpy(&header, (void*)vin, 32);', 'memcpy(&header, vin, sizeof(header));')
    change('out = ((StreamTransform)visitor)(&header, out, out + offset);',
           '''out = reinterpret_cast<unsigned char*>(visitor(header.input, reinterpret_cast<S_00da40e0_Entry*>(out),
            reinterpret_cast<S_00da40e0_AgentData*>(out + offset)));''')
    # DA3F90 can pass a transformed body to updateFunc after the branch.
    arrays = '                S_00da40e0_MotionState motionStates[4];\n                S_00da40e0_CdBody cdBodies[4];\n'
    begin = s.index('// @fnv 0x00da3f90')
    end = s.index('inline void hkVector4::setZero4', begin)
    body = s[begin:end]
    pos = body.index('            if (entry->m_ucAgentType & 8)')
    if body.count(arrays) != 1:
        raise ValueError('recheck transformed filter scratch lifetime')
    change(body, body[:pos] + arrays.replace('                ', '            ') + body[pos:].replace(arrays, ''))
    return header + '#include "fnv_win32_hk_move.h"\n' + s
