"""Win32 cell/scene teardown: graph layout, last owner and borrowed 3D nodes."""
from x86_cell_eviction import HANDLER
from x86_doors import block, edit

CELL = 'src/fallout_shared/tesobjectcell.cpp'
WORLD = 'src/fallout_shared/tesworldspace.cpp'
CULLER = 'src/fallout/ai/highactorculler.cpp'
GRAPH = 'include/BSPortalGraph.h'


def portal_lifetime(text, path):
    if path == GRAPH:
        text = edit(text, 'template <class T> class NiTPointerList;', '''#include "NiTPointerList.h"
#include "NiTObjectArray.h"
#include "BSSimpleArray.h"
class BSPortal;
struct PortalRoomList : NiTPointerList<NiPointer<NiRefObject>> {
    ~PortalRoomList();
};''')
        text = edit(text, 'size 0x78 (here 0x8)', 'size 0x78')
        return edit(text, '    NiPointer<NiNode> portalRoot;', '''    BSPortalGraph();
    ~BSPortalGraph() override;
    NiTPointerList<BSOcclusionPlane*> occluders{};
    NiTPointerList<BSPortal*> portals{};
    PortalRoomList rooms{};
    NiPointer<NiRefObject> roomRoot;
    PortalRoomList accumulatedRooms{};
    NiTObjectArray<NiPointer<NiAVObject>> alwaysRender;
    NiPointer<NiNode> portalRoot;
    NiTPointerList<NiPointer<NiAVObject>> attach;
    NiTPointerList<NiPointer<NiAVObject>> detach;
    BSSimpleArray<NiPointer<NiNode>> unbound;''')
    if path == 'include/TESObjectCELL.h':
        return edit(text, '    void CellRefLockEnter();', '''    void ClearReference3D();
    void ClearPortalGraph();
    void CellRefLockEnter();''')
    if path == 'include/TESWorldSpace.h':
        return edit(text, '    BSPortalGraph* TESPackage_GetOnChangeIdle();', '''    BSPortalGraph* TESPackage_GetOnChangeIdle();
    BSPortalGraph* PeekPortalGraph();
    void ClearPortalGraph();''')
    if path == CULLER:
        return edit(text, 'g_TES->GetParentWorldSpace()->TESPackage_GetOnChangeIdle()',
                    'g_TES->GetParentWorldSpace()->PeekPortalGraph()')
    if path == HANDLER:
        text = edit(text, '    void TESObjectCELL_ClearReference3D();\n', '')
        return edit(text, 'apCell->TESObjectCELL_ClearReference3D();', 'cell->ClearReference3D();')
    if path == WORLD:
        text = block(text, 'void __fastcall _ref_00726070(void*);\n\n// @fnv 0x006698d0',
                     'struct Flt\n', '''// @fnv 0x006698d0
BSPortalGraph* TESWorldSpace::PeekPortalGraph()
{
    return static_cast<BSPortalGraph*>(spPortalGraph.node);
}

''')
        return block(text, 'struct FUN_00583270_sub_cls\n',
                     '// These legacy calls retain the original full-width result', '')
    if path != CELL:
        return text
    text = edit(text, 'extern TESObjectCELL* _g_thePlayer;', '')
    text = edit(text, 'extern RefX* g_thePlayer;\n', '')
    text = edit(text, '    using fnv_0054cd20::g_thePlayer;\n', '')
    text = edit(text, 'if (ref != g_thePlayer)', 'if (static_cast<void*>(ref) != ::_g_thePlayer)')
    text = block(text, 'struct FUN_0054b800_class\n', 'struct FUN_0054da00_class\n', '')
    text = block(text, 'namespace fnv_00545c10 {', '}  // namespace fnv_00545c10', '')
    text = edit(text, '}  // namespace fnv_00545c10', '')
    text = block(text, 'struct X54\n', 'struct FormType\n', '')
    return ('class PlayerCharacter;\nextern PlayerCharacter* _g_thePlayer;\n' + text +
            '\n#include "fnv_win32_portal_graph.inl"\n#include "fnv_win32_clear_reference.inl"\n')
