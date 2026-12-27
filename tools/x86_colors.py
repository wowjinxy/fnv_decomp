"""Win32 NiColor startup storage and verified three-component references."""

import re

from x86_doors import block, edit


def shader_colors(text):
    # All five staging declarations describe the RGB triplet. Do not
    # change unrelated uses of 00439090 with different receiver types.
    text = block(text, 'struct Key\n', 'struct AllocationManager\n', 'using Key = ::NiColor;\n')
    text = edit(text, 'Key(*key).FUN_00439090(&DAT_011f4998)',
                'FnvShadeRGB::Different(Key(*key), ::DAT_011f4998)')
    text = block(text, 'struct SelectColor\n', 'extern bool DAT_011ad80d;\nstruct SelectMaterial',
                 'using SelectColor = ::NiColor;\n')
    text = edit(text, 'extern SelectColor DAT_011f4998;\n', '')
    text = block(text, 'struct Vec91\n', 'extern bool DAT_011ad80d;\nstruct Color91',
                 'using Vec91 = ::NiColor;\n')
    text = block(text, 'struct Vec98\n', 'struct Data98\n', 'using Vec98 = ::NiColor;\n')
    text = block(text, 'struct PColor\n', 'struct PAlpha\n', 'using PColor = ::NiColor;\n')
    text = edit(text, 'struct AttributeTester\n{\n    bool FUN_00439090(const void* property);\n};\n', '')
    text = block(text, '    AttributeTester primary;\n', 'struct DrawLight\n',
                 '''    ::NiColor primary;
    ::NiColor alternate;
};
static_assert(offsetof(LightProperties, primary) == 0xd4);
static_assert(offsetof(LightProperties, alternate) == 0xe0);
''')
    text = edit(text, 'extern int DAT_011f4998;\n', '')
    for name in ('primary', 'alternate'):
        text = edit(text, f'properties->{name}.FUN_00439090(property)',
                    f'FnvShadeRGB::Different(properties->{name}, *property)')
    for name in ('Matches', 'MatchesAlternate'):
        text = edit(text, f'bool {name}(const void* property)', f'bool {name}(const ::NiColor* property)')
    text = edit(text, 'struct ExtraPassContext\n',
                'static_assert(offsetof(DrawLight, properties) == 0xf8);\nstruct ExtraPassContext\n')
    # 0050DD50 writes specular at E0; ambient starts at C8 (004BC280).
    text = edit(text, '    PColor ambient;', '    PColor specular;')
    text = edit(text, '((PSceneColors*)scene->colors)->ambient.', '((PSceneColors*)scene->colors)->specular.')
    text = edit(text, 'blackAmbient', 'hasSpecular', 3)
    text = edit(text, 'struct PRenderer\n',
                '''static_assert(offsetof(PSceneColors, diffuse) == 0xd4 && offsetof(PSceneColors, specular) == 0xe0);
static_assert(offsetof(PMaterial, color) == 0x28 && offsetof(PMaterial, alternate) == 0x34);
struct PRenderer
''')
    for obj, field, count in [('mat', 'externalColor', 2), ('material', 'alternate', 1)]:
        receiver = f'({obj}->{field} ? {obj}->{field} : &{obj}->color)'
        text, n = re.subn(re.escape(receiver) + r'\s*->HasEqualComponents\(DAT_011f4998\)',
                          f'FnvShadeRGB::Equal(*{receiver}, ::DAT_011f4998)', text)
        if n != count:
            raise ValueError('unexpected material color comparisons')
    text = edit(text, 'color->GetColor().HasEqualComponents(DAT_011f4998)',
                'FnvShadeRGB::Equal(color->GetColor(), ::DAT_011f4998)', 2)
    text = edit(text, 'light->data->color.Equal(DAT_011f4998)',
                'FnvShadeRGB::Equal(light->data->color, ::DAT_011f4998)')
    for receiver, count in [('light->data->color', 2), ('((PSceneColors*)scene->colors)->specular', 1),
                            ('((PSceneColors*)scene->colors)->diffuse', 1)]:
        text = edit(text, receiver + '.FUN_00439090(DAT_011f4998)',
                    f'FnvShadeRGB::Different({receiver}, ::DAT_011f4998)', count)
    return '#include "fnv_shade_rgb.h"\n' + text


def port_colors(text, path):
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        return shader_colors(text)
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
