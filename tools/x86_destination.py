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
    return request_copy(s, path)


def request_copy(s, path):
    # PC 006E26A0 only constructs the base/members and copies common
    # fields. A virtual call here would dispatch to partially built data.
    if path == SHARED + 'pathingrequest.cpp':
        # 006B37B0/006B37E0/006DADB0 adjust to the NiRefObject base
        # at +10 before every refcount change. Use typed NiPointer.
        s = '#define FNV64_NIPOINTER_INLINE_BODIES\n' + s
        s = edit(s, 'reinterpret_cast<PathingAvoidPointerView*>(&spAvoidNodeArray)->Assign('
                 'reinterpret_cast<PathingAvoidNodeArray*>(new PathingAvoidNodeArrayStorage));',
                 'spAvoidNodeArray = reinterpret_cast<PathingAvoidNodeArray*>(new PathingAvoidNodeArrayStorage);')
        s = edit(s, 'reinterpret_cast<PathingAvoidPointerView*>(&spAvoidNodeArray)->Get()->',
                 'spAvoidNodeArray->', 2)
        start = s.index('struct Base_006e26a0\n')
        end = s.index('struct PathingDebugOutput\n', start)
        s = s[:start] + '''// @fnv 0x006e26a0
PathingRequest::PathingRequest(PathingRequest* source) : spAvoidNodeArray(0)
{
    source->PathingRequest::CopyTo(this);
}

''' + s[end:]
        start = s.index('struct EBase\n')
        end = s.index('// @fnv 0x006e2620', start)
        s = s[:start] + s[end:]
        s = edit(s, 'FUN_006e2620::~FUN_006e2620()', 'PathingRequest::~PathingRequest()')
        s = edit(s, '    FUN_006e2620(this);',
                 '    reinterpret_cast<PathingRequest*>(this)->PathingRequest::~PathingRequest();')
        s = edit(s, '        FUN_00aa1460(this, 0xb0);',
                 '        NiMemObject::operator delete(this, sizeof(PathingRequest));')
        s = edit(s, 'struct FUN_006dad70_shell : public PathingRequest\n'
                 '{\n    void DestroyPathingRequest();\n};\n', '')
        s = edit(s, 'void __thiscall FUN_006dad70_shell::DestroyPathingRequest()',
                 'void PathingRequest::DestroyPathingRequest()')
        # The anonymous union suppresses automatic 00540720 construction.
        s = edit(s, ': spAvoidNodeArray(0)', ': PathingActorState(), spAvoidNodeArray(0)', 2)
        s += '''
PathingActorData::PathingActorData()
    : m_pActorBaseFormItem(nullptr), m_pInventoryChangesValue(nullptr), m_bCanIgnoreLocks(false)
{}
static_assert(sizeof(PathingActorData) == 12);
static_assert(offsetof(PathingActorData, m_bCanIgnoreLocks) == 8);
static_assert(offsetof(PathingRequest, PathingActorState) == 0x5C);
static_assert(sizeof(PathingAvoidNodeArray) == 0x18);
// 0106D030 + 10 -> 00ACBB70.
PATHING_REQUEST_TYPE PathingRequest::GetType()
{
    return PATHING_REQUEST_TYPE_PATHING_REQUEST_STANDARD;
}
static_assert(offsetof(PathingRequest, spAvoidNodeArray) == 0x94);
'''
    if path == 'include/PathingRequestHide.h':
        s = edit(s, 'PathingRequestHide(Actor* aRequest);',
                 'PathingRequestHide(PathingRequestHide* source);\n'
                 '    PATHING_REQUEST_TYPE GetType() override;')
    if path == 'include/PathingRequestFlee.h':
        s = edit(s, 'PathingRequestFlee(PathingRequestOwner* owner);',
                 'PathingRequestFlee(PathingRequestFlee* source);')
    if path == SHARED + 'pathingrequesthide.cpp':
        start = s.index('class HideActorView\n')
        end = s.index('// @fnv 0x006e5510', start)
        s = s[:start] + s[end:]
        start = s.index('// @fnv 0x006e5640')
        end = s.index('// The original cleanup entry', start)
        s = s[:start] + '''// @fnv 0x006e5640
PathingRequestHide::PathingRequestHide(PathingRequestHide* source)
    : PathingRequest(source)
{
    ThreatLocation = source->ThreatLocation;
    fMinHideDistance = source->fMinHideDistance;
    Destination.SetUnused();
}

''' + s[end:]
        s += '''
#include "PATHING_REQUEST_TYPE.h"
// 0106D32C + 10 -> 0081B6C0.
PATHING_REQUEST_TYPE PathingRequestHide::GetType()
{
    return PATHING_REQUEST_TYPE_PATHING_REQUEST_HIDE;
}
'''
    if path == SHARED + 'pathingrequestflee.cpp':
        start = s.index('class PathingRequestOwner\n')
        end = s.index('// Initializes the base request', start)
        s = s[:start] + s[end:]
        start = s.index('// Constructs the base from the owner')
        end = s.index('// @fnv 0x006e5470', start)
        s = s[:start] + '''// @fnv 0x006e5400
PathingRequestFlee::PathingRequestFlee(PathingRequestFlee* source)
    : PathingRequest(source)
{
    fMinFleeDistance = source->fMinFleeDistance;
}

''' + s[end:]
        s = edit(s, 'void PathingRequestFlee::CopyToWithFleeData(', 'void PathingRequestFlee::CopyTo(')
        s += '''
#include "PATHING_REQUEST_TYPE.h"
// 0106D300 + 10 -> 009CBB10.
PATHING_REQUEST_TYPE PathingRequestFlee::GetType()
{
    return PATHING_REQUEST_TYPE_PATHING_REQUEST_FLEE;
}
// 006E53C0 has no derived state to release before 006DAD70.
PathingRequestFlee::~PathingRequestFlee() = default;
static_assert(sizeof(PathingRequestFlee) == 0xB4);
static_assert(offsetof(PathingRequestFlee, fMinFleeDistance) == 0xB0);
'''
    if path == AI + 'movement/actormover.cpp':
        header = '#include "../../../../include/PathingRequest.h"'
        s = edit(s, header, header + '\n#include "PathingRequestFlee.h"\n#include "PathingRequestHide.h"')
        for addr, kind in [('006e26a0', ''), ('006e5400', 'Flee'), ('006e5640', 'Hide')]:
            typename = 'PathingRequest' + kind
            s = edit(s, '(*(NiPointer<BackgroundPathRequest14>*)&spCurrentRequest) = '
                     f'new FUN_{addr}((const BackgroundPathRequest14*)apRequest);',
                     f'spCurrentRequest = new {typename}('
                     f'static_cast<{typename}*>(const_cast<PathingRequest*>(apRequest)));')
    return s
