"""Share the PC DX9 shader creator registry between init, cache and shutdown."""
from x86_doors import edit

CONSOLE = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
HLSL = CONSOLE + 'niconsolepersistentsrctexturerendererdata.cpp'
SHADER = CONSOLE + 'nid3dshader.cpp'
CACHE = CONSOLE + 'nid3dgpuprogramcache.cpp'
INIT = 'src/staging/blk_00e80000_o2.cpp'
STOP = 'src/staging/blk_00e80000_o2_rtm_variant.cpp'
HEADER = '#include "fnv_win32_shader_creators.h"\n'
STORAGE = '''
bool DAT_0126fa00 = false;
NiD3DShaderProgramCreator* DAT_0126fa3c = nullptr;
NiD3DShaderProgramCreator* DAT_0126fa50 = nullptr;
NiD3DShaderProgramCreator* DAT_0126fa54 = nullptr;
'''


def shader_creators(text, path):
    if path == SHADER:
        return HEADER + text
    if path == INIT:
        for declaration in ('extern FUN_00e91b90_Class* DAT_0126fa54;', 'extern int DAT_0126fa50;',
                            'extern bool DAT_0126fa00;', 'extern const unsigned char DAT_010bc868[];'):
            text = text.replace(declaration + '\n', '')
        for name in ('NiD3DShaderProgramCreatorAsm__SDMInit', 'NiD3DShaderProgramCreatorObj__SDMInit',
                     'CreateHLSLShaderProgramCreator'):
            text = text.replace('void __cdecl ' + name + '();', 'using ::' + name + ';')
        text = text.replace('DAT_0126fa50 = (int)p;', 'DAT_0126fa50 = p;')
        text = text.replace('(NiD3DShaderProgramCreator*)DAT_0126fa50', 'DAT_0126fa50')
        text = text.replace('(const char*)DAT_010bc868, p', '"vso", p')
        return HEADER + STORAGE + text
    if path == STOP:
        text = edit(text, 'extern "C" void __cdecl ResetGlobalString();\n', '')
        for declaration in ('extern unsigned char DAT_0126fa00;', 'extern NiD3DShaderProgramCreator* DAT_0126fa3c;',
                            'extern NiD3DShaderProgramCreator* DAT_0126fa50;',
                            'extern NiD3DShaderProgramCreator* DAT_0126fa54;'):
            text = text.replace(declaration + '\n', '')
        return HEADER + text
    if path == HLSL:
        return HEADER + text.replace('struct NiD3DShaderProgramCreator;\n', '').replace(
            'extern NiD3DShaderProgramCreator* DAT_0126fa3c;\n', '')
    if path == CACHE:
        # E8E113: same HLSL creator, local extended interface at slots 9 and 10.
        text = text.replace('extern ShaderFactory8e* DAT_0126fa3c;\n', '')
        return HEADER + text.replace('ShaderFactory8e* pkFactory = DAT_0126fa3c;',
                                     'auto* pkFactory = reinterpret_cast<ShaderFactory8e*>(DAT_0126fa3c);')
    return text
