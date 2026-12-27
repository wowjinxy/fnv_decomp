"""Win32 timing and animation reads of the Main INI collection."""
from x86_doors import edit


def port_animation_settings(s, path):
    if path == 'src/generated/global_object_initializers.cpp':
        # Keep 0101DF44 (0.2f) and other constant users separate from
        # the mutable blend setting. Only migrate its registration.
        for key, default in (('011c5724', '1.0f'), ('011c56fc', 'g_011c56fc_arg1'),
                             ('011c5740', '0.0f'), ('011e0474', 'g_011e0474_arg1')):
            s = edit(s, f'GlobalObject_0044f440 g_{key}(g_{key}_arg0, {default});\n', '')
        return s
    if path == 'src/fallout/misc/main.cpp':
        s = edit(s, 'extern SetA g_011c5724;\n', '')
    elif path == 'src/fallout_shared/facegen/bsfacegenninode.cpp':
        s = edit(s, 'extern Setting g_011c5724;\n', '')
    elif path == 'src/fallout/ai/middlehighprocess.cpp':
        # 00929E3E, 00929ED2 and 00929F15 all scale by the same value.
        s = edit(s, 'extern Setting g_settingStub;\n', '')
        s = edit(s, 'g_settingStub.Float()', '::g_011c5724.Float()', 3)
        s = edit(s, 'extern GlobalObject_0044f440 g_011c5724;\n', '')
        s = edit(s, 'extern GlobalObject_0044f440 g_011e0474;\n', '')
        s = edit(s, '*g_011e0474.Float()', '*::g_011e0474.Float()')
    elif path == 'src/fallout_shared/animation.cpp':
        s = edit(s, 'extern GlobalObject_0044f440 g_011c5724;\n', '')
        s = edit(s, 'extern BlendSettings DAT_011c56fc, DAT_011c5740, DAT_011c5724;\n', '')
        for key in ('011c56fc', '011c5740', '011c5724'):
            s = edit(s, f'DAT_{key}.Setting_Float_00403e20()', f'::g_{key}.Float()')
            if key != '011c5740':
                s = edit(s, f'extern "C" int DAT_{key};\n', '')
                s = edit(s, f'Setting_Float_00403e20(&DAT_{key})', f'::g_{key}.Float()')
    else:
        return s
    count = 2 if path == 'src/fallout_shared/animation.cpp' else 1
    s = edit(s, '*g_011c5724.Float()', '*::g_011c5724.Float()', count)
    return '#include "fnv_x86_animation_settings.h"\n' + s
