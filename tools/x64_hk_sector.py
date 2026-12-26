"""Win32 variable-size Havok agent-sector results, D96530 / D965B0."""
import re

from x64_hk_dynamics import POST, SECTOR
from x64_hk_job_insert import BROAD, SIM

UTILS = SIM.rsplit('/', 1)[0] + '/hkpdynamicsjobqueueutils.cpp'
CONTINUOUS = SIM.rsplit('/', 2)[0] + '/continuous/hkpcontinuoussimulation.cpp'

# Receiver, island, local argument type, number of exit paths.
LOCK_USERS = {
    CONTINUOUS: ('world', 'entities[0]->handle', 'unsigned', 2),
    SECTOR: ('tl->world', 'island', 'Island *', 1),
    BROAD: ('device', '(*conn)->lockId', 'int v', 2),
    POST: ('(*tl)', 'acc', 'Accum* a', 1),
}


def port_sector(s, path):
    if path == UTILS:
        if re.findall(r'// @fnv (0x\w+)', s) != ['0x00d96530', '0x00d965b0']:
            raise ValueError('recheck agent sector provider')
        return '#include "fnv_win32_hk_sector.inl"\n'
    if path not in LOCK_USERS and path != SIM + '.cpp':
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'recheck {path}: {old}')
        s = s.replace(old, new)

    if path in LOCK_USERS:
        receiver, arg, decl, exits = LOCK_USERS[path]
        prefix = 'void __thiscall ' if path in (CONTINUOUS, POST) else 'void '
        for old, method, count in [
            ('FUN_00c911d0' if path == BROAD else 'EnterLock', 'lock', 1),
            ('hkpWorld_unlockIslandForConstraintUpdate', 'unlock', exits),
        ]:
            change(f'{prefix}{old}({decl});', '')
            change(f'{receiver}->{old}({arg});',
                   f'reinterpret_cast<hkpWorld*>({receiver})->{method}IslandForConstraintUpdate('
                   f'reinterpret_cast<hkpSimulationIsland*>({arg}));', count)
        if path == CONTINUOUS:
            # Respect the unit's local intrinsics and vector ownership macros.
            include = '#include "../../../../../../../include/hkVector4.h"'
            change(include, include + '\n#include "hkpWorld.h"')
            return s
        s = '#include "hkpWorld.h"\n' + s

    if path in (BROAD, SIM + '.cpp'):
        prefix = 'extern "C" ' if path == BROAD else ''
        change(prefix + 'void* __cdecl hkpAgentSectorHeader_allocate(int numTasks, int numAgentNnEntriesPerTask);', '')
        if path != BROAD:
            change('void* __cdecl hkpAgentSectorHeader_allocate(int, int);', '')
        change('hkpAgentSectorHeader_allocate(', 'FnvAgentSectorHeader::allocate(', 1 if path == BROAD else 2)
    elif path == SECTOR:
        change('struct Statistics { int maximum, added, removed, changed; CommandBuffer commands; };', '')
        change('struct Batch { int field00, field04, field08; Statistics *results[1]; };', '')
        change('Batch *batch;', 'FnvAgentSectorHeader *batch;')
        change('storeResults(Statistics *s,', 'storeResults(FnvAgentSectorResult *s,')
        change('CommandBuffer *b = &s->commands;', 'auto *b = &s->commands;')
        change('nextJobOut->batch->results[nextJobOut->index]', 'nextJobOut->batch->result(nextJobOut->index)', 2)
    else:
        start = s.index('struct ShapeCmds\n')
        end = s.index('struct Caller;', start)
        if s[start:end].count('struct ') != 3 or 'Shape* shapes[1];' not in s[start:end]:
            raise ValueError('recheck post-collision records')
        s = s[:start] + s[end:]
        change('ShapeList* m_20;', 'FnvAgentSectorHeader* m_20;')
        change('Shape* shape =', 'auto* shape =')
        for i in ('(short)(i + 4)', '(short)i'):
            change(f'->shapes[{i}]', f'->result({i})')
        for old, field in zip(('m_iWordAt00', 'm_iWordAt04', 'm_8', 'm_iThirdValue'),
                              ('maximum', 'added', 'removed', 'changed')):
            change('shape->' + old, 'shape->' + field)
        change('shape->m_10.m_iElementCount', 'shape->commands.size', 3)
        change('shape->m_10.get()', 'shape->commands.get()')
        change('->hkpAgentSectorHeader_deallocate();', '->deallocate();')
        change('extern void* DAT_0fdf044;',
               'extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);')
        change('((void*(__stdcall*)(unsigned int))DAT_0fdf044)(DAT_0126835c)', 'TlsGetValue(DAT_0126835c)')
        for addr, marker in [('010d3de4', 'LtNarrowPhase'), ('010d3dd4', 'StPostCollide'),
                             ('010d3dc8', 'MinumCmds'), ('01076f38', 'lt')]:
            change(f'extern void* DAT_{addr};', '')
            change(f'&DAT_{addr}', f'"{marker}"')
    return '#include "fnv_win32_hk_sector.h"\n' + s
