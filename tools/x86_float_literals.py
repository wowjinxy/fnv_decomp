"""Verified Win32 read-only constants, not mutable setting objects."""
import re
from x86_doors import edit


# PC .rdata 0101DF44 = 3E4CCCCD. The animation blend constructor
# uses it as a default but these other callers load it directly.
STANDALONE = {
    'src/fallout/ai/mobileobject.cpp': 'float g_011c56fc_arg1',
    'src/fallout_shared/tesobjectrefr.cpp': 'const float g_011c56fc_arg1',
    'src/staging/blk_00ca0000_o2_rtm_variant.cpp': 'const float g_011c56fc_arg1',
    'src/speedtree/treeengine.cpp': 'float DAT_0101df44',
    'src/staging/blk_00cc0000_o2.cpp': 'float DAT_0101df44',
    'src/staging/blk_00dc0000_o2.cpp': 'float DAT_0101df44',
}
GROUPED = {
    'src/fallout/ai/playercharacter_o2_variant_rtm_variant.cpp': ('', 1),
    'src/fallout/interface/menus/vatsmenu.cpp': ('', 2),
    'src/fallout_shared/pathfinding/pathsmootherpov.cpp': ('AvoidNodes::', 4),
    # 00B3D358 and 00B3D396 construct the leaf via 00B3D720 (+10).
    'src/speedtree/leafinfo_ob1_variant.cpp': ('', 1),
}


def port_float_literals(s, path):
    if path == 'src/staging/blk_00dc0000_o2.cpp':
        # 00DD50F0 initializes to 0.1, mode zero uses 0.2 and mode one 0.05.
        s = edit(s, 'extern float DAT_0101e2bc;', 'static constexpr float DAT_0101e2bc = 0.1f;')
        s = edit(s, 'extern float DAT_010181bc;', 'static constexpr float DAT_010181bc = 0.05f;')
    if path in STANDALONE:
        decl = STANDALONE[path]
        name = decl.split()[-1]
        return edit(s, f'extern {decl};', f'static constexpr float {name} = 0.2f;')
    if path in GROUPED:
        prefix, count = GROUPED[path]
        decl, = re.findall(r'(?m)^extern const float [^;\n]*, DAT_0101df44[^;\n]*;', s)
        s = edit(s, decl, decl.replace(', DAT_0101df44', ''))
        s = edit(s, prefix + 'DAT_0101df44', '0.2f', count)
    return s
