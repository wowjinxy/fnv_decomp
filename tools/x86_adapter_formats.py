"""Wire DX9 startup, adapter enumeration and cleanup to the same Win32 list."""
from x86_doors import block, edit
from x86_shader_creators import CONSOLE, INIT, STOP

RENDERER = CONSOLE + 'niconsolerenderer.cpp'
HEADER = '#include "fnv_win32_adapter_formats.h"\n'


def adapter_formats(text, path):
    if path == INIT:
        text = edit(text, 'void __cdecl AddKeyToList(int);', 'using ::AddKeyToList;')
        return HEADER + block(text, 'struct ListNode_b5254 {', '#include "NiMaterialProperty.h"',
                              '#include "fnv_win32_adapter_formats.inl"\n\n')
    if path == RENDERER:
        text = edit(text, 'extern "C" unsigned int DAT_0126f0f8;\n', '')
        text = edit(text, 'FUN_00e7bc90(obj, &DAT_0126f0f8)', 'FUN_00e7bc90(obj, &g_adapterFormats)')
        text = block(text, 'class E6EC20List {', 'extern E6EC20Device* g_pkE6EC20Device;', '')
        text = edit(text, 'extern E6EC20List g_kE6EC20List;\n', '')
        return HEADER + edit(text, 'g_kE6EC20List.RemoveAll();', 'g_adapterFormats.RemoveAll();')
    if path == STOP:
        return HEADER + edit(text, 'extern "C" void __cdecl ShutdownE6EC20();\n', '')
    return text
