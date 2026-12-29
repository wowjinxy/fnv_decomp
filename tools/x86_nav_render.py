"""Win32 NavMeshRender lifecycle, separate from the shader constructor recovery."""
from x86_doors import block, edit

MAIN = 'src/fallout/misc/main.cpp'
GETTER = 'src/fallout_shared/pathfinding/navmeshobstaclemanager.cpp'
OWNER = 'src/fallout_shared/pathfinding/pathingdebuggeometry.cpp'
STAGE = 'src/staging/blk_006a0000_od.cpp'
HEADER = '#include "fnv_win32_nav_render.h"\n'


def nav_render(text, path):
    if path == MAIN:
        text = edit(text, '    void NavMeshRender_Update();\n', '')
        text = edit(text, 'Service* __cdecl NavMeshRender_GetSingleton();\n', '')
        return edit(text, 'namespace FrameUpdate {', HEADER + 'namespace FrameUpdate {')
    if path == GETTER:
        text = edit(text, 'extern int DAT_011d6e2c;', HEADER)
        return edit(text, '\nint __cdecl NavMeshRender_GetSingleton()',
                    '\nFUN_006a2a20* __cdecl NavMeshRender_GetSingleton()')
    if path == OWNER:
        # Isolate the scene-node map policies from the unrelated by-value
        # NavMeshPOVData map in the obstacle manager and rendering units.
        return ('#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiNode.h"\n'
                '#include "fnv_win32_nav_render.inl"\n' + text)
    if path != STAGE:
        return text
    # Replace only the two types confirmed by the map RTTI. The separate
    # generated set-value body also has obstacle users; leave it alone.
    for begin, end in (
        ('extern int DAT_0106b52c;', 'struct Dummy0042f800\n'),
        ('// RTTI at vftable 0x0106b56c', 'extern void NiFreeAlias(void*);'),
        ('struct FUN_006a29f0\n', '// Deletes the object held in DAT_011d6e2c'),
        ('struct FUN_006a3580_class\n', 'void* __cdecl NiMalloc(unsigned int);'),
        ('struct FUN_006a6370_class\n', 'extern char SG6202[];'),
        ('namespace fnv_006a64e0 {', 'struct BaseS\n'),
        ('struct FUN_006a2a20\n{\n    int f0;', '// Allocates a new FUN_006a2a20'),
        ('class SlotSource;\n', 'struct FNVValue\n'),
        ('class Base_b9345\n', '// @fnv 0x006a68f0'),
        ('class FUN_006a65b0\n', 'class ArrayBase6B42F0\n'),
        ('namespace fnv_006a3580 {', 'namespace fnv_006bfb90 {'),
    ):
        text = block(text, begin, end, '')
    text = edit(text, 'delete (FUN_006a29f0*)DAT_011d6e2c;', 'delete DAT_011d6e2c;')
    text = edit(text, 'DAT_011d6e2c = (int)new', 'DAT_011d6e2c = new')
    return HEADER + text
