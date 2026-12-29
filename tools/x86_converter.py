"""Connect renderer setup and NiMain shutdown to the same Win32 converter."""
from x86_doors import edit

CONVERTER = 'src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp'
SDM = 'src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp'
RENDERER = 'src/fallout_shared/renderer.cpp'


def image_converter(text, path):
    if path == CONVERTER:
        text = edit(text, 'extern NiImageConverter* DAT_011f4a7c;',
                    'NiImageConverter* DAT_011f4a7c = nullptr;')
    elif path == SDM:
        text = edit(text, 'void __cdecl NiImageConverter__SDMShutdown();\n', '')
        text = edit(text, '        NiImageConverter__SDMShutdown();',
                    '        fnv_00a76b30::NiImageConverter__SDMShutdown();')
    elif path == RENDERER:
        text = edit(text, 'void __cdecl AssignImageConverter(void*);\n', '')
        # 004DAC7E allocates a 0xa00-byte NiDevImageConverter. Its native
        # construction remains unresolved; only the transfer is restored here.
        text = edit(text, '    AssignImageConverter(new ShaderInitializer);',
                    '    fnv_00a76b60::AssignImageConverter(\n'
                    '        reinterpret_cast<::NiImageConverter*>(new ShaderInitializer));')
    else:
        return text
    return '#include "fnv_win32_converter.h"\n' + text
