"""Win32: finish direct CompileFiles calls to the navigation map and diagnostic sink."""
from x86_doors import SHARED, block, edit


def compile_nav(s, path):
    if path == 'include/TES.h':
        return edit(s, 'NavMeshInfoMap* GetActiveCell();', 'NavMeshInfoMap* GetNavMeshInfoMap();')
    if path == SHARED + 'tes.cpp':
        s = block(s, 'extern TESDataHandler* g_pkDataHandler45A;', '// @fnv 0x0045af00', '''\
static_assert(offsetof(TES, pNavMeshInfoMap) == 0xbc);
static_assert(offsetof(TESDataHandler, bSaveLoad) == 0x61a);
static_assert(sizeof(NavMeshInfoMap) == 0x40);

''')
        s = edit(s, 'NavMeshInfoMap* Owner45A::TES_GetNavMeshInfoMap()', 'NavMeshInfoMap* TES::GetNavMeshInfoMap()')
        s = edit(s, 'g_pkDataHandler45A', '::g_dataHandler', 2)
        return edit(s, 'm_pkNavMeshInfoMap', 'pNavMeshInfoMap', 3)
    if path == SHARED + 'tesdatahandler.cpp':
        s = block(s, '// Exe 0x00463070: unit-local Interface view;', 'struct EffectSettingCollection\n', '')
        s = '#include "fnv_program_flow.h"\n' + s
        s = edit(s, 'fnv_00463070::TesdatahandlerInterfaceView::PrintDebugMessage(', '::ProgramFlow(', 4)
    # Only the no-argument, map-returning calls were verified. Keep both
    # reads in CompileFiles (004646C7 and 004646D6), as in the PC image.
    calls = {SHARED + 'tesdatahandler.cpp': 2,
             SHARED + 'pathfinding/navmesh_loadsave.cpp': 5,
             SHARED + 'pathfinding/pathfind.cpp': 2}
    if path in calls:
        return edit(s, 'g_TES->GetActiveCell()', 'g_TES->GetNavMeshInfoMap()', calls[path])
    return s
