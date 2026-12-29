"""Win32 render-state callers: distinguish blend enable (27) from depth (7)."""
from x86_doors import block, edit

SHADER = 'src/bsshader/'
MAIN = 'src/fallout/misc/main.cpp'
INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
WATER = 'src/fallout_shared/teswater.cpp'
STAGE = 'src/staging/blk_00b60000_o2.cpp'
HEADER = '#include "fnv_win32_shader_locks.h"\n'
ALPHA = 'BSRenderState_SetAlphaBlendEnable'
COLOR = 'BSRenderState_SetColorWriteEnable'

# Number of calls through each private class and each address-only declaration.
CALLS = {
    SHADER + 'bscubemapcamera.cpp': (0, 0, 2, 0),
    SHADER + 'bsshader.cpp': (2, 0, 2, 0),
    SHADER + 'bsshaderaccumulator.cpp': (4, 0, 0, 1),
    SHADER + 'bsshadernolighting.cpp': (0, 0, 1, 0),
    SHADER + 'imagespaceeffectwaterdisplacement.cpp': (0, 0, 2, 0),
    SHADER + 'shadowlightshader.cpp': (0, 0, 0, 1),
    INTERFACE: (1, 0, 0, 0),
    MAIN: (1, 3, 0, 4),
    WATER: (0, 1, 0, 1),
    STAGE: (2, 0, 0, 1),
}


def setters(text):
    # Use the native DX9 bridge and lock tables from shaderbuffer.cpp.
    text = edit(text, '#include "bsrenderstate_packet_decls.h"',
                '#include "bsbatchrenderer_render_state.h"\n' + HEADER)
    for signature, state, value in (
            ('SetDepthBufferEnabled(bool abEnabled, BSRENDERSTATE_LOCK aeLock)', 27, 'abEnabled'),
            ('SetColorWriteMask(unsigned int auiMask, BSRENDERSTATE_LOCK aeLock)', 168, 'auiMask')):
        start = text.index('void BSRenderState::' + signature)
        old = text[start:text.index('\n}', start) + 2]
        first = f'bool {value}' if state == 27 else f'unsigned {value}'
        name = ALPHA if state == 27 else COLOR
        text = edit(text, old, f'''void __cdecl {name}({first}, int aeLock)
{{
    BSRenderState_SetRenderState({state}, {value}, aeLock);
}}''')
    return text


def shader_locks(text, path):
    if path == SHADER + 'bsrenderstate.h':
        return setters(text)
    if path == SHADER + 'bsrenderstate_h_unit.cpp':
        return block(text, '// pdb: class BSRenderState,', '#include "bsrenderstate.h"', '')
    if path not in CALLS:
        return text
    alpha, color, raw_alpha, raw_color = CALLS[path]
    if alpha or color:
        owner = 'BSRenderStateManager_' + path.rsplit('/', 1)[1][:-4]
        text = block(text, 'class ' + owner + '\n', '    static void __cdecl SetColorWriteMask(unsigned int, unsigned int);\n};', '')
        text = edit(text, '    static void __cdecl SetColorWriteMask(unsigned int, unsigned int);\n};', '')
        text = edit(text, owner + '::SetDepthBufferEnabled(', ALPHA + '(', alpha)
        text = edit(text, owner + '::SetColorWriteMask(', COLOR + '(', color)
    if raw_alpha:
        decl = 'void __cdecl FUN_00b97fa0(int, int);'
        if path.endswith('/bscubemapcamera.cpp'):
            decl = 'void FUN_00b97fa0(int, int);'
        elif path.endswith('/imagespaceeffectwaterdisplacement.cpp'):
            decl = 'void __cdecl FUN_00b97fa0(int abEnabled, int aeLock);'
        text = edit(text, decl + '\n', '')
        text = edit(text, 'FUN_00b97fa0(', ALPHA + '(', raw_alpha)
    if raw_color:
        decl = 'void __cdecl FUN_00b98380(int auiMask, int aeLock);'
        if path in (MAIN, WATER):
            decl = 'void FUN_00b98380(int, int);'
        elif path.endswith('/bsshaderaccumulator.cpp'):
            decl = 'void __cdecl FUN_00b98380(int, int);'
        text = edit(text, decl + '\n', '', raw_color)
        text = edit(text, 'FUN_00b98380(', COLOR + '(', raw_color)

    if path == INTERFACE:
        text = edit(text, 'extern int DAT_011ff9d8;\n', '')
        text = edit(text, 'DAT_011ff9d8 -= aeLock;', 'DAT_011ff9d8[0] -= aeLock;')
        for name in ('ZEnable', 'ZWriteEnable'):
            text = edit(text, f'void __cdecl BSRenderState_Set{name}(unsigned int, unsigned int);\n', '')
    if path == MAIN:
        for sig in ('ZWriteEnable(int, int)', 'ZEnable(int, int)', 'ZWriteEnable(unsigned int, unsigned int)'):
            text = edit(text, 'void BSRenderState_Set' + sig + ';\n', '')
    if path == STAGE or path.endswith('/shadowlightshader.cpp'):
        text = edit(text, 'void __cdecl BSRenderState_SetZWriteEnable(int abEnabled, int aeLock);\n', '')
    for address, index, applies in (
        ('011ff9dc', 1, path in (INTERFACE, STAGE)),
        ('011ff9f0', 6, path in (INTERFACE, STAGE) or path.endswith(('/bscubemapcamera.cpp',
                                                                    '/imagespaceeffectwaterdisplacement.cpp'))),
        ('011ffa18', 16, path in (WATER, STAGE)),
    ):
        if applies:
            kind = 'unsigned int' if path == WATER else 'int'
            text = edit(text, f'extern {kind} DAT_{address};\n', '')
            text = edit(text, 'DAT_' + address, f'DAT_011ff9d8[{index}]')
    return HEADER + text
