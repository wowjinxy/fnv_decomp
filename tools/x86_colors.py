"""Win32 NiColor startup storage and verified three-component references."""

from x86_doors import edit


def port_colors(text, path):
    # One constexpr constructor for the native header and all former
    # inline copies, so both values exist before dynamic initialization.
    if path == 'include/NiColor.h':
        return edit(text, 'NiColor(float red, float green, float blue);',
                    'constexpr NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}')
    if path == 'src/gamebryo2.2/corelibs/nimain/nicolor.cpp':
        return text + '\n#include "fnv_color_values.inl"\n'
    ctor = 'inline NiColor::NiColor(float red, float green, float blue) : r(red), g(green), b(blue)'
    if path in ('src/gamebryo2.2/corelibs/nimain/nifogproperty.cpp', 'src/bsshader/shadowscenenode_fog_decls.h'):
        return edit(text, ctor + '\n{}\n', '')
    if path == 'src/staging/blk_00b80000_o2.cpp':
        return edit(text, 'inline NiColor::NiColor(float x, float y, float z) : r(x), g(y), b(z) {}\n', '')
    if path == 'src/staging/blk_00c80000_o2.cpp':
        return edit(text, ctor + ' {}\n', '')

    black = '#include "NiColor.h"\nextern NiColor DAT_011f4998;\n'
    white = '#include "NiColor.h"\nextern NiColor DAT_011a9b7c;\n'
    if path == 'src/bsshader/bsshaderlightingproperty.cpp':
        text = edit(text, ctor + ' {}\n', '')
        for addr, channel in zip(('98', '9c', 'a0'), 'rgb'):
            text = edit(text, f'extern float DAT_011f49{addr};\n', '')
            text = edit(text, f'== DAT_011f49{addr}', f'== ::DAT_011f4998.{channel}')
        return text
    if path == 'src/gamebryo2.2/corelibs/nianimation/nimaterialcolorcontroller.cpp':
        for addr, channel, local in zip(('98', '9c', 'a0'), 'rgb', ('red', 'green', 'blue')):
            text = edit(text, f'extern unsigned int DAT_011f49{addr};\n', '')
            text = edit(text, f'*(unsigned int*)&{local} = DAT_011f49{addr};',
                        f'{local} = ::DAT_011f4998.{channel};')
        return black + text
    if path == 'src/bsshader/lighting30shader.cpp':
        return black + edit(text, 'extern Color3 DAT_011f4998;\n', '')
    if path == 'src/staging/blk_00c00000_o2.cpp':
        return black + edit(text, 'extern C08 DAT_011f4998;\n', '')
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderconstantmap.cpp':
        text = edit(text, 'extern NiPoint3 DAT_011f4998;\n', '')
        for axis, channel in zip('xyz', 'rgb'):
            text = edit(text, f'vec4.{axis} = DAT_011f4998.{axis};', f'vec4.{axis} = ::DAT_011f4998.{channel};')
        return black + text
    if path == 'src/fallout/interface/forenderedmenuracesex.cpp':
        text = edit(text, 'extern S_007fb5a0_Point3 DAT_011f4998;\n', '')
        return black + edit(text, 'S_007fb5a0_Point3 kIntersectionOffset = DAT_011f4998;',
                            'S_007fb5a0_Point3 kIntersectionOffset = {DAT_011f4998.r, DAT_011f4998.g, DAT_011f4998.b};')
    if path == 'src/bsshader/precipitationshader.cpp':
        text = edit(text, 'extern NiPoint3 g_011a9b7c;\n', '')
        return white + edit(text, 'm_a0 = g_011a9b7c;', '''m_a0.x = DAT_011a9b7c.r;
    m_a0.y = DAT_011a9b7c.g;
    m_a0.z = DAT_011a9b7c.b;''')
    if path == 'src/fallout/magic/magicprojectile.cpp':
        text = edit(text, 'extern const float DAT_011a9b7c[];\n', '')
        return white + edit(text, 'pMaterial->FUN_004534f0(DAT_011a9b7c);',
                            'pMaterial->FUN_004534f0(&DAT_011a9b7c.r);', 2)
    return text
