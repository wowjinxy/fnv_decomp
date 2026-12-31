"""Connect the Win32 TES collision override and its real INI switches."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_world_callbacks import REFERENCE

INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
SETTINGS = ('011ca3ec', '011ca394', '011d8b78', '011d8afc')


def world_filter(text, path):
    if path == REFERENCE:
        text = edit(text, 'extern void FNV2062_NodeSetFlag();\n', '')
        return block(text, 'namespace fnv_005764f0 {', 'void __cdecl bhkNiCollisionObject_ResetSim(NiNode*, bool);',
                     '#include "fnv_win32_world_filter.inl"\n\n')
    if path == INTERFACE:
        for name in SETTINGS:
            text = edit(text, f'extern Setting g_{name};\n', '')
    if path in (GLOBALS, GLOBAL_HEADER):
        for name in SETTINGS:
            kind = '0044f440' if name == '011d8b78' else '0045cf30'
            if path == GLOBALS:
                value = f'g_{name}_arg1' if name == '011d8b78' else '0'
                text = edit(text, f'GlobalObject_{kind} g_{name}(g_{name}_arg0, {value});\n', '')
            else:
                text = edit(text, f'extern GlobalObject_{kind} g_{name};\n', '')
                text = edit(text, f'extern const char g_{name}_arg0[];\n', '')
        if path == GLOBAL_HEADER:
            text = edit(text, 'extern const float g_011d8b78_arg1;\n', '')
    return text
