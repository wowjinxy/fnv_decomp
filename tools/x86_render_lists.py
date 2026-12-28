"""Win32 BSShaderProperty pass arrays, including the staged allocation variants."""
from x86_doors import block, edit

SHADER = 'src/bsshader/bsshaderproperty.cpp'
GRASS = 'src/bsshader/tallgrassshader.cpp'
TILE = 'src/bsshader/tileshaderproperty.cpp'
STAGE = 'src/staging/blk_00ba0000_o2.cpp'


def render_lists(text, path):
    if path == SHADER:
        text = block(text, 'struct FUN_00baa000_shell :', '// @fnv 0x00a81450',
                     '#include "fnv_win32_render_lists.inl"\n\n')
        text = block(text, 'struct FUN_00ba8e20\n', 'namespace fnv_00bb73f0 {', '')
        text = block(text, 'struct FUN_00ba9820_shell :', 'struct FUN_00bb73f0_shell\n', '')
        text = edit(text, '((FUN_00ba9820_shell*)this)->BSShaderProperty_CheckSilhouetteRenderPassArray(1);',
                    'reinterpret_cast<BSShaderProperty*>(this)->CheckSilhouetteRenderPassArray(1);')
        return edit(text, '((FUN_00ba95e0_shell*)this)->FUN_00ba95e0(1);',
                    'reinterpret_cast<BSShaderProperty*>(this)->CheckCreateRenderPassArray(1);')
    if path == GRASS:
        text = edit(text, '#include "tallgrassshader_decls.h"',
                    '#include "../../include/MemoryManager.h"\nextern MemoryManager g_memoryManager;')
        text = block(text, '// Creates the constants object with', 'struct Prop\n', '')
        text = block(text, 'extern int DAT_010b8480;\n// @fnv 0x00ba9230', 'struct FUN_00ba8e50\n', '')
        text = block(text, 'extern int DAT_010b8480;\nextern int DAT_00ffdead;', 'void __cdecl FUN_00e804d0(void*);', '')
        return block(text, 'extern int DAT_010b8480;\n\nnamespace ba94b0 {', 'struct State_c160\n', '')
    if path == STAGE:
        # BB3470 uses the same 011F6238 -> AA4060, independently of the lists.
        text = edit(text, '((MemoryManager*)&DAT_011f6238)->Deallocate(m_pResource);',
                    'g_memoryManager.Deallocate(m_pResource);')
        text = block(text, '// EnsureAllocated\n', 'class BAA0E0Base\n', '')
        return block(text, 'namespace fnv_00ba9660 {', 'struct FogVector4\n', '')
    if path == TILE:
        text = edit(text, '    void InitializeConstants(unsigned int);\n', '')
        return edit(text, '    InitializeConstants(1);',
                    '    reinterpret_cast<BSShaderProperty*>(this)->CheckCreateRenderPassArray(1);')
    return text
