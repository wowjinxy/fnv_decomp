"""Win32 004DC360, E73EB0: resize the actual renderer's primary target."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE


def recreate_device(text, path):
    if path == 'include/NiDX9Renderer.h':
        return edit(text, '    bool BeginOffScreenFrame();',
                    '    int Recreate(unsigned width, unsigned height);\n    bool BeginOffScreenFrame();')
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'void __cdecl RecreateRenderDevice();\n', '')
        return 'void __cdecl RecreateRenderDevice();\n' + edit(
            text, '        RecreateRenderDevice();', '        ::RecreateRenderDevice();')
    if path == 'src/staging/blk_004c0000_od.cpp':
        # The native renderer owns the entry and its request state; retain
        # the message buffer (004DC330) and the independent display getters.
        return block(text, 'extern int DAT_011c70e0;', '// @fnv 0x004de070', '')
    if path == CONSOLE + '.cpp':
        return block(text, 'namespace fnv_00e73eb0 {', 'struct S00e76450_Entry', '')
    if path == 'src/fallout_shared/renderer.cpp':
        return text + '\n#include "fnv_win32_recreate.inl"\n'
    return text
