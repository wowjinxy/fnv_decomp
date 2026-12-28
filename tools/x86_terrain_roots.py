"""Unify Win32 terrain LOD roots across creation, updates and shutdown."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS

HEADER = '#include "fnv_win32_terrain_roots.h"\n'
MAIN = 'src/fallout/misc/main.cpp'
TERRAIN = 'src/fallout_shared/distant terrain system/bgsterrainmanager.cpp'
CREATE = 'src/staging/blk_006e0000_od.cpp'
GETTERS = 'src/staging/blk_004e0000_od.cpp'


def terrain_roots(text, path):
    if path in (GLOBAL_HEADER, GLOBALS):
        for address in ('011d86bc', '011d86a8', '011d8690'):
            text = edit(text, f'GlobalObject_00633c90 g_{address}', f'NiPointer<NiNode> g_{address}')
        return HEADER + text if path == GLOBAL_HEADER else text
    if path == MAIN:
        text = block(text, 'struct GlobalObject_00633c90\n{\n    GlobalObject_00633c90& operator=(void*);',
                     '// Clears the three global objects', '')
        return edit(text, 'extern NiPointer<NiNode> g_011d86bc;', HEADER)
    if path == TERRAIN:
        text = block(text, '// NiNodeHolder_bgsterrainmanager:', '#include "../../../include/TESObjectREFR.h"', HEADER)
        text = edit(text, 'extern NiNodeHolder_bgsterrainmanager DAT_011d86bc;\n', '')
        text = edit(text, 'DAT_011d86bc', 'g_011d86bc', 2)
        return text + '''
// 004EA9A0/C0/E0 all call the borrowing pointer getter (00559450).
NiNode* BGSTerrainManager::GetLODLandRoot() { return g_011d86a8; }
NiNode* BGSTerrainManager::GetLODObjectRoot() { return g_011d8690; }
NiNode* BGSTerrainManager::GetTreeNode() { return g_011d86bc; }
'''
    if path == CREATE:
        text = block(text, '// Select the original sized constructor-failure deallocation. NiNode also',
                     'struct Mem490', '')
        text = edit(text, 'extern NiPointer<NiNode> DAT_011d86a8, DAT_011d8690;\n', '')
        text = edit(text, '// Reads the worldspace LOD settings and creates the terrain and scene roots.',
                    HEADER + '#include "fnv_win32_terrain_roots.inl"\n')
        return block(text, '            if (!(NiNode*)DAT_011d86a8 && (NiNode*)spLODRoot)',
                     '\n        }\n    }\n}', '            AttachTerrainRoots(spLODRoot);')
    if path == GETTERS:
        text = edit(text, 'extern NiPointer<NiNode> g_011d86bc;\n', '')
        text = block(text, 'struct FUN_004ea9e0_Class\n', 'extern "C" void* DAT_010231f4;', '')
        end = '}  // namespace fnv_004ea9c0'
        text = block(text, 'struct GlobalObject_00633c90 : BSStringT<char>\n', end, '')
        return edit(text, end, '')
    return text
