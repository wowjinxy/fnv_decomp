"""One Win32 slot per menu graph, shared by startup, recreation and cleanup."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS

ROOTS = '#include "fnv_win32_menu_roots.h"\n'
MAIN = 'src/fallout/misc/main.cpp'
MAIN_HEADER = 'src/fallout/misc/main.h'
SCENE = 'src/fallout/misc/scenegraph.cpp'
DESTROY = 'src/staging/blk_004c0000_od.cpp'
GETTERS = 'src/staging/blk_005a0000_od.cpp'
SCRIPT = 'src/fallout_shared/tesscriptfunctions.cpp'


def menu_roots(text, path):
    if path == GLOBAL_HEADER:
        for name in ('011dee84', '011deca4'):
            text = edit(text, f'extern GlobalObject_00633c90 g_{name};\n', '')
        return ROOTS + text
    if path == GLOBALS:
        # Restore FA2380 immediately before FA23A0. The shared native
        # scene overlay had moved the regular slot into main.cpp.
        text = edit(text, '// @fnv 0x00fa23a0', 'NiPointer<SceneGraph> g_011dee84(0);\n// @fnv 0x00fa23a0')
        return edit(text, 'GlobalObject_00633c90 g_011deca4(0);', 'NiPointer<SceneGraph> g_011deca4(0);')
    if path == MAIN_HEADER:
        text = block(text, '// Shared classes: NiMemObject,', '#include "../../../include/NiMemObject.h"', ROOTS)
        text = edit(text, '    static NiPointer<SceneGraph> spMenuSceneGraph;\n', '')
        return edit(text, '    spMenuSceneGraph = new SceneGraph(', '    g_011deca4 = new SceneGraph(')
    if path == MAIN:
        text = edit(text, 'NiPointer<NiNode> g_011dee84;\n', '')
        text = edit(text, 'NiPointer<SceneGraph> Main::spMenuSceneGraph;',
                    'void CreateMenuRootNode3D() { Main::CreateMenuRootNode3D(); }')
        text = edit(text, 'namespace fnv_004dc590 { void Interface3DSceneGraph_Destroy(); }\n', '')
        return edit(text, 'fnv_004dc590::Interface3DSceneGraph_Destroy();', 'Interface3DSceneGraph_Destroy();')
    if path == SCENE:
        return text.rstrip() + '\n' + ROOTS + '''template NiPointer<SceneGraph>::NiPointer(SceneGraph*);
#include "fnv_win32_menu_roots.inl"
'''
    if path == DESTROY:
        return ROOTS + block(text, 'struct Flt\n{\n    operator unsigned int();\n};\n// pdb: class Date,',
                             'unsigned char TESRenderer_GetFullScreen();', '')
    if path == GETTERS:
        return block(text, 'extern NiPointer<NiNode> g_011dee84;', 'extern int DAT_011c6f18;', '')
    if path == SCRIPT:
        for decl in ('NiNode* __cdecl TESMain_GetMenuRoot();', 'void* __cdecl TESMain_Get3DMenuRoot();',
                     'void* TESMain_GetMenuRoot();', 'void* TESMain_Get3DMenuRoot();'):
            text = edit(text, decl + '\n', '')
        return ROOTS + text
    return text
