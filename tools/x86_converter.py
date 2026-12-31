"""Connect renderer setup and NiMain shutdown to the same Win32 converter."""
from x86_doors import block, edit

CONVERTER = 'src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp'
SDM = 'src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp'
RENDERER = 'src/fallout_shared/renderer.cpp'
DEV = 'src/gamebryo2.2/corelibs/nimain/nidevimageconverter.cpp'

CREATE = '''
// 004DAC7E allocates the full PC footprint, including the unused tail
// after the list. Do not allocate just the currently described fields.
NiImageConverter* CreateDevImageConverter()
{
    static_assert(sizeof(NiDevImageConverter) == 0xa00);
    constexpr unsigned bytes = 0xa00;
    auto* storage = static_cast<NiDevImageConverter*>(NiMemObject::operator new(bytes));
    if (!storage)
        return nullptr;
    try {
        return new (storage) NiDevImageConverter;
    } catch (...) {
        NiMemObject::operator delete(storage, bytes);
        throw;
    }
}
'''


def image_converter(text, path):
    if path == CONVERTER:
        text = edit(text, 'extern NiImageConverter* DAT_011f4a7c;',
                    'NiImageConverter* DAT_011f4a7c = nullptr;')
    elif path == SDM:
        text = edit(text, 'void __cdecl NiImageConverter__SDMShutdown();\n', '')
        text = edit(text, '        NiImageConverter__SDMShutdown();',
                    '        fnv_00a76b30::NiImageConverter__SDMShutdown();')
    elif path == DEV:
        text = edit(text, 'void __cdecl _delete(void*, unsigned int);\n', '')
        text = edit(text, '_delete(this, 0xA00);', 'NiMemObject::operator delete(this, 0xA00);')
        text += CREATE
    elif path == RENDERER:
        text = edit(text, 'void __cdecl AssignImageConverter(void*);\n', '')
        text = block(text, 'struct ShaderInitializer\n{', 'struct Sub130\n', '')
        text = edit(text, '    AssignImageConverter(new ShaderInitializer);',
                    '    fnv_00a76b60::AssignImageConverter(::CreateDevImageConverter());')
    else:
        return text
    return '#include "fnv_win32_converter.h"\n' + text
