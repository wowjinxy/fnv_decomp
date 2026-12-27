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


# Audited PC FLD counts by unit for 0101E2BC (0.1f), 010181BC (0.05f).
# Limit replacement to these users, not every similar symbol in matching source.
TENTHS = {
    'src/bsshader/boltshaderproperty.cpp': (1, 0),
    'src/bsshader/debugshader.cpp': (0, 1),
    'src/bsshader/imagespaceeffectradialblur.cpp': (1, 0),
    'src/fallout/ai/combat/combatprocedureengagetarget.cpp': (2, 0),
    'src/fallout/ai/combat/muzzleflash.cpp': (1, 0),
    'src/fallout/ai/mobileobject_o2_variant_rtm_variant.cpp': (0, 1),
    'src/fallout/audio/impactmixer.cpp': (6, 0),
    'src/fallout/interface/forenderedmenu.cpp': (0, 2),
    'src/fallout_shared/bgscamerashot.cpp': (1, 0),
    'src/fallout_shared/bgsdecalmanager.cpp': (1, 0),
    'src/fallout_shared/pathfinding/pathbuilder.cpp': (3, 0),
    'src/fallout_shared/teswaterform.cpp': (0, 1),
    'src/havok/physics/internal/collide/gjk/continuous/hkpcontinuousgsk_gs_nogs_variant.cpp': (1, 0),
    'src/havok/physics/utilities/actions/dashpot/hkpdashpotaction.cpp': (1, 0),
    'src/havok/physics/utilities/actions/spring/hkpspringaction.cpp': (1, 0),
    'src/havok/physics/utilities/charactercontrol/characterproxy/hkpcharacterproxy.cpp': (1, 0),
    'src/havok/physics/utilities/weapons/hkpmountedballgun_rtm_variant.cpp': (0, 1),
    'src/speedtree/branchinfo.cpp': (1, 0),
    'src/speedtree/treeengine.cpp': (0, 1),
    'src/speedtree/treeengine_ob1_variant.cpp': (1, 0),
    'src/staging/blk_004e0000_od.cpp': (1, 0),
    'src/staging/blk_00500000_od.cpp': (1, 1),
    'src/staging/blk_00920000_od.cpp': (1, 0),
    'src/staging/blk_00ca0000_o2.cpp': (2, 0),
    'src/staging/blk_00cc0000_o2.cpp': (4, 0),
}


def fixed_reads(s, path, name, value, reads):
    # These imports also occur in C linkage blocks and comma-separated lists.
    decl = rf'(?m)^extern (?:"C" )?(?:const )?float {name};[ \t]*(?://[^\n]*)?\n'
    s, removed = re.subn(decl, '', s)
    if not removed and path != 'src/fallout_shared/teswaterform.cpp':
        line, = re.findall(rf'(?m)^extern (?:const )?float [^;\n]*, {name}\b[^;\n]*;', s)
        s = edit(s, line, line.replace(', ' + name, ''))
    return edit(s, name, value, reads)


def port_float_literals(s, path):
    if path in TENTHS:
        tenths, twentieths = TENTHS[path]
        if tenths:
            # Footstep variation reads the same constant, not an audio setting.
            name = 'g_fFootstepRand_0101e2bc' if path == 'src/fallout/audio/impactmixer.cpp' else 'DAT_0101e2bc'
            s = fixed_reads(s, path, name, '0.1f', tenths)
        if twentieths:
            s = fixed_reads(s, path, 'DAT_010181bc', '0.05f', twentieths)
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
