"""Share Win32 process identities across the agent tables and saved contact types 5-9."""
from x64_hk_bvtree import PAIR, SAVED
from x64_hk_tree_callers import CONVEX, STAGE

INIT = PAIR.split('_gs_ehsc_')[0] + '.cpp'
SINGLE = 'src/staging/blk_00d20000_o2.cpp'


def port_agent_entries(s, path):
    if path not in (CONVEX, STAGE, SAVED, INIT, PAIR, SINGLE):
        return s

    def change(old, new=''):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    if path in (CONVEX, SAVED):
        args = 'int, int, int' if path == CONVEX else 'void'
        change(f'void __cdecl hkConvexListAgent3_process({args});')
        change('&hkConvexListAgent3_process', '&fnv_00d32cd0::hkConvexListAgent3_process')
        if path == CONVEX:
            change('    p->m_pAgentFunction8 = reinterpret_cast<hkAgent3::ProcessFunc>(&fnv_00d32cd0::hkConvexListAgent3_process);',
                   '''    static_assert(offsetof(hkpCollisionDispatcher::Agent3FunctionTable, m_pAgentFunction8)==0x2c);
    p->m_pAgentFunction8 = reinterpret_cast<hkAgent3::ProcessFunc>(&fnv_00d32cd0::hkConvexListAgent3_process);''')
    if path in (STAGE, SAVED):
        change('void __cdecl hkListAgent3_process(void);')
    if path in (CONVEX, STAGE):
        return '#include "fnv_win32_hk_list_entries.h"\n' + s
    if path == SAVED:
        change('void __cdecl process_00d35770(void);')
        change('void __cdecl hkpCollectionAgent3_process(void);')
        change('&process_00d35770', '&hkpCollectionCollectionAgent3::process_00d35770')
    if path == INIT:
        change('extern "C" void __cdecl process_00d35770(void*, void*, void*);')
        change('self->m_k = &process_00d35770;', '''static_assert(offsetof(FUN_00d36270_s, m_k)==0x2c && offsetof(FUN_00d36270_s, m_flag)==0x30);
    self->m_k = &hkpCollectionCollectionAgent3::process_00d35770;''')
    if path == SINGLE:
        change('void __cdecl hkpCollectionAgent3_process();')
        change('void __cdecl Object_InitializeDispatchFunctionTable(int);')
        change('Object_InitializeDispatchFunctionTable(f);', 'Object_InitializeDispatchFunctionTable(reinterpret_cast<void*>(f));')
        change('*(void (**)(void))(f + 0x2c) = &hkpCollectionAgent3_process;',
               '*reinterpret_cast<decltype(&hkpCollectionAgent3_process)*>(f + 0x2c) = &hkpCollectionAgent3_process;')
        change('int process_00d35770(O1T* o1, int a2, int a3, int a4, int a5);')
        change('result = process_00d35770(&o1, entry, agentData, separatingNormal, output);',
               '''static_assert(sizeof(O1T)==128 && offsetof(O1T, unk08)==8 && offsetof(O1T, unk20)==32 &&
                  offsetof(O1T, unk70)==112 && sizeof(int)==sizeof(void*));
    result = reinterpret_cast<int>(hkpCollectionCollectionAgent3::process_00d35770(
        reinterpret_cast<const AgentSubtypeMarker&>(o1), reinterpret_cast<FourByteState*>(entry),
        reinterpret_cast<hkpAgentData*>(agentData), reinterpret_cast<hkVector4*>(separatingNormal),
        *reinterpret_cast<WorldOperationEntry*>(output)));''')
    return '#include "fnv_win32_hk_collection_entries.h"\n#include <cstddef>\n' + s
