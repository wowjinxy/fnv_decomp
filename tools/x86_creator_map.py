"""Win32 E93D80: typed Gamebryo map for D3D shader program creators."""
from x86_doors import block, edit
from x86_shader_creators import CONSOLE, INIT, STOP

FACTORY = CONSOLE + 'nid3dshaderprogramfactory.cpp'
PACKET = CONSOLE + 'nid3dshaderprogramfactory_packet.h'
UTILITY = CONSOLE + 'nid3dutility.cpp'
HEADER = '#include "fnv_win32_creator_map.h"\n'


def creator_map(text, path):
    if path == UTILITY:
        text = block(text, 'extern unsigned int __cdecl __splitpath_s(', '// Splits pcFilename',
                     '#include <stdlib.h>\n' + HEADER + '\n')
        return text.replace('__splitpath_s(', '_splitpath_s(')
    if path == INIT:
        # The program factory now owns all seven slots. Keep the other
        # explicit string-map instantiations in this unit unchanged.
        text = edit(text, 'template class NiTPointerMap<const char*, NiD3DShaderProgramCreator*>;\n', '')
        text = edit(text, 'template class NiTStringTemplateMap<NiTPointerMap<const char*, '
                    'NiD3DShaderProgramCreator*>, NiD3DShaderProgramCreator*>;\n', '')
        text = block(text, 'extern NiTStringTemplateMap<NiTPointerMap<const char*, NiD3DShaderProgramCreator*>',
                     '// @fnv 0x00e933d0', HEADER + '\n')
        return edit(text, 'void __cdecl NiD3DShaderProgramFactory__SDMInit();',
                    'using ::NiD3DShaderProgramFactory__SDMInit;')
    if path == STOP:
        text = edit(text, 'extern "C" void __cdecl NiD3DShaderProgramFactory_UnregisterShaderCreator(void*);\n', HEADER)
        return edit(text, 'void* p = DAT_0126fa3c;', 'auto* p = DAT_0126fa3c;')
    if path not in (FACTORY, PACKET):
        return text
    text = block(text, 'typedef NiTStringTemplateMap<NiTPointerMap<const char*, NiShader*>, NiShader*> CreatorMap;',
                 'struct DirectoryEntry', HEADER + '#include <cstring>\n#include <cctype>\n')
    if path == PACKET:
        return text
    text = edit(text, 'extern "C" void __cdecl _NiFree_00aa10f0(void*);\n', '')
    text = edit(text, HEADER, '#include "fnv_win32_creator_map.inl"\n')
    text = block(text, 'extern "C" void* __cdecl _NiMalloc(unsigned int size);',
                 'namespace fnv_00e92ee0 {', '')
    text = edit(text, 'NiD3DShaderProgramFactory::CreateFactoryInstance();', 'CreateCreatorMap();')
    text = edit(text, '        CreateFactoryInstance();', '        CreateCreatorMap();')
    text = edit(text, 'SetAt(lower, reinterpret_cast<NiShader*>(creator))', 'SetAt(lower, creator)')
    text = block(text, '// The creator map at DAT_0126fa14', '// @fnv 0x00e93260', '')
    text = text.replace('((CreatorMapView*)NiD3DShaderProgramFactory_ms_pkShaderCreators)',
                        'NiD3DShaderProgramFactory_ms_pkShaderCreators')
    text = edit(text, '->AdvanceToNextEntry(pvIter, pcExt, pkTestCreator)', '->GetNext(pvIter, pcExt, pkTestCreator)')
    text = edit(text, 'NiD3DShaderProgramCreator* NiD3DShaderProgramFactory_GetShaderCreator(const char* p2);',
                'using ::NiD3DShaderProgramFactory_GetShaderCreator;')
    text = block(text, 'void __cdecl NiD3DUtility_GetSplitPath(', 'int __cdecl FUN_00a305b0(', '')
    text = block(text, 'namespace fnv_00e932f0 {', '// @fnv 0x00e932f0', '')
    text = edit(text, '}  // namespace fnv_00e932f0', '')
    text = edit(text, 'void* __cdecl NiD3DShaderProgramFactory_GetShaderCreator(',
                'NiD3DShaderProgramCreator* __cdecl NiD3DShaderProgramFactory_GetShaderCreator(')
    text = edit(text, 'char acFileExt[256];\n    void* creator;',
                'char acFileExt[256]{};\n    NiD3DShaderProgramCreator* creator;')
    text = edit(text, 'char converted = FUN_00ec67aa(source[index]);',
                'char converted = (char)tolower(source[index]);')
    return edit(text, '((FUN_00a53c30_Map*)NiD3DShaderProgramFactory_ms_pkShaderCreators)->FUN_00a53c30(',
                'NiD3DShaderProgramFactory_ms_pkShaderCreators->GetAt(')
