"""Bind verified shader model reads and the unsigned shadow filter limit on PC."""
from x86_doors import block, edit


# Numbers of reads in the native source. 00B68286 and 00BACBCA each
# supply two comparisons from one PC load. BB6BC2 and BB6DB0 are inlined.
MODEL_READS = {
    'src/bsshader/boltshader.cpp': 1,
    'src/bsshader/bsdistanttreeshader.cpp': 2,
    'src/bsshader/bsshadermanager.cpp': 1,
    'src/bsshader/bsshaderpplightingproperty.cpp': 3,
    'src/bsshader/debugshader.cpp': 2,
    'src/bsshader/lighting30shader.cpp': 1,
    'src/bsshader/particleshader.cpp': 3,
    'src/bsshader/shadowlightshader.cpp': 4,
    'src/bsshader/shadowscenenode.cpp': 1,
    'src/bsshader/tallgrassshader.cpp': 3,
    'src/bsshader/watershader.cpp': 2,
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dgpuprogramcache.cpp': 2,
    'src/staging/blk_00c00000_o2.cpp': 1,
}


FILTER = '''// PC 004DC0C0. 0042F5A0 and 00403940 are unsigned min/max.
// The outer unsigned max with zero is an identity, even for negative INI input.
void __cdecl BSShaderManager_SetShadowFilter(unsigned int requested)
{
    unsigned int limit = DAT_011f91c0 < 5 ? 0u : 2u;
    DAT_011f948c = requested < limit ? requested : limit;
}

'''


def shader_level(text, path):
    if path in MODEL_READS:
        for decl in ('extern int ', 'extern "C" int ', 'extern int _'):
            text = text.replace(decl + 'fnv_particle_shader_renderer_level;\n', '')
        text = text.replace('matching fnv_particle_shader_renderer_level,', 'matching the renderer level,')
        text = text.replace('when _fnv_particle_shader_renderer_level is', 'when the renderer level is')
        text = text.replace('_fnv_particle_shader_renderer_level', 'fnv_particle_shader_renderer_level')
        text = edit(text, 'fnv_particle_shader_renderer_level', '::DAT_011f91c0', MODEL_READS[path])
        if path == 'src/bsshader/bsshadermanager.cpp':
            text = 'unsigned int DAT_011f948c;\n' + text
        elif path == 'src/bsshader/shadowlightshader.cpp':
            text = edit(text, 'extern unsigned int DAT_011f91b0, DAT_011f948c;',
                        'extern unsigned int DAT_011f91b0;')
        elif path == 'src/bsshader/tallgrassshader.cpp':
            text = edit(text, 'extern unsigned int DAT_011f948c;\n', '')
        if path.endswith(('/bsshaderpplightingproperty.cpp', '/tallgrassshader.cpp', '/shadowscenenode.cpp')):
            # PC 00B68400, 00BACBDF, 00B9DD1C test bits in the low byte.
            kind = 'unsigned char' if path.endswith('/bsshaderpplightingproperty.cpp') else 'char'
            text = edit(text, f'extern {kind} DAT_011f91d8;\n', '')
            text = edit(text, '(DAT_011f91d8 & ', '(static_cast<unsigned char>(::DAT_011f91d8) & ')
        if path == 'src/bsshader/shadowscenenode.cpp':
            # 00B5EA33 reads the same model, then overrides all four bytes of the mask.
            text = edit(text, 'extern int DAT_011f91c0;\n', '')
            text = edit(text, 'extern int DAT_011f91d8;\n', '')
            text = edit(text, 'fnv_00b5e870::DAT_011f91d8', '::DAT_011f91d8', 3)
            text = edit(text, 'extern int DAT_011ad868;', 'int DAT_011ad868 = -1;')
    elif path == 'src/fallout_shared/renderer.cpp':
        text = edit(text, 'int __cdecl FUN_00b4f4a0();\n', '')
        text = edit(text, 'int ft = FUN_00b4f4a0();', 'const char* ft = BSShaderManager::GetRenderModeName();')
        text = edit(text, 'void __cdecl SetBSStringCapacity(int);\n', '')
        text = edit(text, 'SetBSStringCapacity(*::g_011c76cc.Setting_Int());',
                    'BSShaderManager_SetShadowFilter(*::g_011c76cc.Setting_Int());')
    elif path == 'src/staging/blk_004c0000_od.cpp':
        text = block(text, 'extern int DAT_011f948c;\n', '// @fnv 0x004dc100', FILTER)
    else:
        return text
    return '#include "fnv_win32_shader_level.h"\n' + text
