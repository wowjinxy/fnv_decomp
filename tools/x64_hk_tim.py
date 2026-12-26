"""Bind the three Win32 agent invalidation clients to the CFDBE0 definition."""
from x64_hk_entry import CONTACT

WORLD = 'src/havok/physics/dynamics/world/'
TIM = 'src/staging/blk_00ce0000_od.cpp'
SIM = WORLD + 'simulation/hkpsimulation.cpp'
AGENT = WORLD + 'util/hkpworldagentutil.cpp'
HEADER = '#include "fnv_win32_hk_tim.h"\n'
NAME = 'hkAgentNnMachine_InvalidateTimInAgent'


def port_contact_tim(s, path):
    if path == TIM:
        assert s.count('// @fnv ') == 1
        body = s[s.index('// @fnv 0x00cfdbe0'):]
        body = body.replace('DAT_01012054', '-1.0f')
        return HEADER + body.replace('pTimNode->normal = _mm_setzero_ps();',
                                     'for (float& lane : pTimNode->normal) lane = 0.0f;')
    if path == SIM:
        calls = [('aiArg1', 'aiArg2', 1), ('(int)pair', '(int)processInput', 5)]
    elif path == AGENT:
        calls = [('entity->m_pEntries[i].m_pInventoryEntryData', 'collisionInput', 1)]
    elif path == CONTACT + 'hkpsavecontactpointsutil.cpp':
        calls = [('entry', 'collisionInput', 1)]
    else:
        return s

    decl, = (line for line in s.splitlines() if 'void ' in line and NAME + '(' in line)
    s = s.replace(decl, HEADER)
    for node, context, n in calls:
        old = NAME + '(' + node + (',' if n == 5 else ', ') + context + ');'
        assert s.count(old) == n
        node = node.removeprefix('(int)')
        context = context.removeprefix('(int)')
        s = s.replace(old, NAME + '(reinterpret_cast<InvalidateTimDetail::Node*>(' + node +
                      '), *reinterpret_cast<const InvalidateTimDetail::Input*>(' + context + '));')
    return s
