"""Win32 path requests: distinguish the destination from the hide threat."""
from x86_doors import edit

SHARED = 'src/fallout_shared/pathfinding/'
AI = 'src/fallout/ai/'
CALLERS = {
    AI + 'combat/combatprocedureevade.cpp': ('fleeRequest', 2),
    AI + 'combat/combatproceduresearch.cpp': ('losReq', 1),
    AI + 'highprocess.cpp': ('_area', 1),
    AI + 'middlehighprocess_iso_variant.cpp': ('request', 1),
}


def port_destination(s, path):
    if path in CALLERS:
        receiver, count = CALLERS[path]
        s = edit(s, receiver + '.PathingRequest_SetNoDestination();',
                 receiver + '.PathingRequest::PathingRequest_SetNoDestination();', count)
    if path == AI + 'highprocess.cpp':
        for name in ('request', 'move'):
            s = edit(s, name + '.PathingRequest_SetNoDestination();',
                     f'reinterpret_cast<::PathingRequest*>(&{name})->PathingRequest_SetNoDestination();')
    if path == 'src/staging/blk_008c0000_od.cpp':
        start = s.index('struct FUN_006d2c00_shell\n')
        end = s.index('// @fnv 0x008df000', start)
        s = s[:start] + s[end:]
        s = edit(s, 'void __thiscall FUN_008df000_shell::PathingRequest_SetNoDestination()',
                 'void PathingRequest::PathingRequest_SetNoDestination()')
        s = edit(s, '((FUN_006d2c00_shell*)((char*)this + 0x34))->FUN_006d2c00();',
                 'Destination.SetUnused();')
    if path == SHARED + 'pathingrequestcoveredmove.cpp':
        # The 006E5510 constructor here builds the hide request, not
        # covered move. Its real definition belongs with the other overload.
        start = s.index('extern char DAT_0106d32c;')
        end = s.index('struct SaveBuffer6e4', start)
        if s[start:end].count('// @fnv ') != 1 or '// @fnv 0x006e5510' not in s[start:end]:
            raise ValueError('Unexpected hide constructor boundary')
        s = s[:start] + s[end:]
    if path == SHARED + 'pathingrequesthide.cpp':
        start = s.index('struct HidePathView\n')
        end = s.index('// @fnv 0x006e5640', start)
        s = s[:start] + '''// @fnv 0x006e5510
// Before the novtable redeclaration: both constructors install the
// same derived vtable. 0101E704 is 0x43000000 (128.0f).
PathingRequestHide::PathingRequestHide()
{
    fMinHideDistance = 128.0f;
    Destination.SetUnused();
}

''' + s[end:]
        s = edit(s, 'reinterpret_cast<HidePathView*>(&Destination)->FUN_006d2c00();',
                 'Destination.SetUnused();')
        # 0106D32C + 8 is the virtual override at 006E56F0.
        s = edit(s, 'void PathingRequestHide::CopyTo_006e56f0(', 'void PathingRequestHide::CopyTo(')
        s += '''
static_assert(sizeof(PathingRequest) == 0xB0);
static_assert(offsetof(PathingRequest, Destination) == 0x34);
static_assert(offsetof(PathingLocation, uiFlags) == 0x26);
static_assert(sizeof(PathingRequestHide) == 0xDC);
static_assert(offsetof(PathingRequestHide, ThreatLocation) == 0xB0);
static_assert(offsetof(PathingRequestHide, fMinHideDistance) == 0xD8);
'''
    return s
