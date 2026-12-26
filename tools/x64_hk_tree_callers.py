"""Route Win32 list and collection calls to the PC five- and six-argument processors."""
import re
from x64_hk_bvtree import PAIR, STREAM, PROCESS, PROCESS_HEADER

LIST = 'src/havok/physics/collide/agent/compoundagent/list/hkplistagent_rtm_variant.cpp'
OLD = 'src/havok/physics/collide/agent/deprecated/convexlist/hkpconvexlistagent_rtm_variant.cpp'
CONVEX = 'src/havok/physics/collide/agent3/convexlist3/hkpconvexlistagent3.cpp'
STAGE = 'src/staging/blk_00da0000_o2.cpp'


def port_tree_callers(s, path):
    if path not in (LIST, OLD, CONVEX, STAGE, STREAM, PAIR, PROCESS):
        return s

    def sub(pattern, new='', count=1):
        nonlocal s
        s, n = re.subn(pattern, new, s)
        if n != count:
            raise ValueError(f'{path}: {pattern} matched {n} times')

    def call(old, track, data, container, hits, output, guards):
        def view(typ, expr):
            if expr.startswith('*'):
                return f'*reinterpret_cast<{typ}*>({expr[1:]})'
            return f'reinterpret_cast<{typ}&>({expr})'

        sub(re.escape(old), f'''static_assert({guards});
    fnv_00da4aa0::hkAgent1nMachine_Process({track},
        {view('const fnv_00da4aa0::Q14', data)},
        {container}, {hits}, {view('fnv_00da4aa0::Q6', output)});''')

    if path in (PROCESS, PAIR):
        s = '#include "fnv_win32_hk_pairprocess.h"\n' + s
        sub(r'(hkpShapeKey(?:_S)? m_uiShapeKeyB;\s*};)', r'''\1
static_assert(sizeof(ShapeKeyCombination)==8 && offsetof(ShapeKeyCombination, m_uiShapeKeyB)==4);''')
        if path == PROCESS:
            return s

    if path in (STREAM, PAIR):
        sub(r'void __cdecl BuildShapeCollectionBWorldOperations\([^\n]+?\);')
        if path == STREAM:
            for keys in ('hitList.begin()', '0'):
                call(f'BuildShapeCollectionBWorldOperations(m_agentTrack,in3,shapeContainer,{keys},output);',
                     'm_agentTrack', 'in3', 'shapeContainer', 'nullptr' if keys == '0' else keys, 'output',
                     '''offsetof(hkpBvTreeStreamAgent, m_agentTrack)==0x30 && sizeof(in3)==128 &&
        offsetof(AgentSubtypeMarker, m_input)==12 && offsetof(AgentSubtypeMarker, m_aTb)==32 &&
        offsetof(AgentSubtypeMarker, m_vSubtypePosition)==112''')
        else:
            sub(r'int __cdecl calcAabbAndQueryTree\([^;]+;', '')
            sub('hkBvTreeAgent3::calcAabbAndQueryTree', 'hkBvTreeAgent3_calcAabbAndQueryTree', 2)
            sub(r'void __cdecl BuildShapePairWorldOperations\([^\n]+?\);')
            sub(r'BuildShapePairWorldOperations\(', 'ProcessAgentSectorsAndChildren_00da5b80(')
            call('BuildShapeCollectionBWorldOperations(*agent1nTrack,modInput,shapeContainerB,shapeKeys,output);',
                 '*agent1nTrack', 'modInput', 'shapeContainerB', 'shapeKeys', 'output',
                 '''sizeof(modInput)==128 && offsetof(AgentSubtypeMarker, m_pAdditionalCollidableBody)==8 &&
        offsetof(AgentSubtypeMarker, m_pRayCastInput)==12 && offsetof(AgentSubtypeMarker, m_kTransform)==32 &&
        offsetof(AgentSubtypeMarker, m_vSubtypePosition)==112''')
        return PROCESS_HEADER + s if path == STREAM else s

    sub(r'(?:extern "C" )?void (?:__cdecl )?hkAgent1nMachine_Process\([^\n]+?\);')
    if path in (CONVEX, LIST):
        sub(r'(?:extern "C" )?void\* __cdecl hkMemoryRouter_getInstance\(\);')
        sub(r'hkMemoryRouter_getInstance\(\)', '(&::hkMemoryRouter::getInstance())', 2)
        s = '#include "hkMemoryRouter.h"\n' + s

    if path == LIST:
        call('hkAgent1nMachine_Process(this->m_dispatcher + 4, &input, bits, dst, a4);',
             '*reinterpret_cast<AgentSectorPointerArray*>(this->m_dispatcher + 4)', 'input',
             'reinterpret_cast<const hkpShapeContainer*>(static_cast<S00d369a0_Container*>(bits))',
             'dst', 'collector', '''sizeof(input)==128 && offsetof(hkpListAgent, m_dispatcher)==12 &&
        offsetof(S00d369a0_ProcessInput, transform)==32 && offsetof(S00d369a0_ProcessInput, tim)==112 &&
        sizeof(S00d369a0_ShapeBase)==16 && offsetof(S00d369a0_Bits, m1C)==28''')
        sub(r'    int a4 = \(int\)&collector;\n')
    elif path == OLD:
        call('hkAgent1nMachine_Process(&streaming(), &big, AddressValue(&bHead->unk14), arr, &d);',
             'reinterpret_cast<AgentSectorPointerArray&>(streaming())', 'big',
             'reinterpret_cast<const hkpShapeContainer*>(&bHead->unk14)',
             'reinterpret_cast<const unsigned*>(arr)', 'd',
             '''sizeof(big)==128 && offsetof(Big, co)==32 && offsetof(Big, vec)==112 &&
        offsetof(Agent, unkp30)==48 && offsetof(ShapeHead, unk14)==20''')
    elif path == CONVEX:
        call('hkAgent1nMachine_Process((keys[count] = -1, cache), context, sub, keys, output);',
             'reinterpret_cast<AgentSectorPointerArray&>(*cache)', '*context',
             'reinterpret_cast<const hkpShapeContainer*>(sub)', 'reinterpret_cast<const unsigned*>(keys)',
             '*output', '''sizeof(Context)==128 && offsetof(Context, transform)==32 && sizeof(hkpConvexShape)==20 &&
        offsetof(Agent, state)+offsetof(StateRecord, cache)==16 && sizeof(Cache)==12''')
        sub('        Cache\\* cache = &agentData->state.cache;', r'\g<0>\n        keys[count] = -1;')
    else:
        sub(r'extern char str_010d50b8\[\];\nextern char str_010c41f8\[\];')
        sub(r'S00da6eb0_TimerMark\(str_010d50b8\);', 'S00da6eb0_TimerMark("TtList3");')
        sub(r'S00da6eb0_TimerMark\(str_010c41f8\);', 'S00da6eb0_TimerMark("Et");')
        call('hkAgent1nMachine_Process(agentData, input, pList, pEventIndex, output);',
             '*reinterpret_cast<AgentSectorPointerArray*>(agentData)',
             '*input',
             'reinterpret_cast<const hkpShapeContainer*>(static_cast<S00da6eb0_Sub*>(pList))',
             'pEventIndex', '*output',
             '''offsetof(S00da6eb0_Ctx, m_pRouter)==4 && sizeof(S00da6eb0_Head)==16 &&
        offsetof(S00da6eb0_List, m_uiSize)==28 && offsetof(S00da6eb0_List, m_uiHash)==80''')
    return PROCESS_HEADER + '#include <cstddef>\n' + s
