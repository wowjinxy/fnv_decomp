"""Win32 Setting::Bool migration (E403). Keep x64 registration unchanged."""
from pathlib import Path
import re

from x86_doors import block, edit


CATALOG = Path(__file__).with_name('x64') / 'fnv_x86_bool_settings.inl'
KEYS = re.findall(r'(?m)^FNV_SETTING\(([0-9a-f]{8}),', CATALOG.read_text(encoding='ascii'))
READS = {
    'src/fallout/ai/alarmpackage.cpp': 6,
    'src/fallout/ai/actor.cpp': 5,
    'src/fallout/ai/backuppackage.cpp': 3,
    'src/fallout/ai/baseprocess.cpp': 3,
    'src/fallout/ai/fleepackage.cpp': 3,
    'src/fallout/ai/lowprocess.cpp': 1,
    'src/fallout/dialogue/menutopic.cpp': 3,
    'src/fallout/interface/interface.cpp': 1,
    'src/fallout/interface/menus/hudmainmenu.cpp': 2,
    'src/fallout/interface/menus/racesexmenu.cpp': 1,
    'src/fallout/magic/activeeffect.cpp': 3,
    'src/fallout/magic/magichiteffect.cpp': 1,
    'src/fallout/misc/taskqueueinterface.cpp': 1,
    'src/fallout_shared/distant terrain system/bgsterrainmanager.cpp': 4,
    'src/fallout_shared/magic/effectsettingcollection.cpp': 1,
    'src/fallout_shared/tes.cpp': 2,
    'src/fallout_shared/tesactorbase.cpp': 3,
    'src/fallout_shared/teschallenge.cpp': 2,
    'src/fallout_shared/tesconditionfunctions.cpp': 1,
    'src/fallout_shared/tescreature.cpp': 3,
    'src/fallout_shared/tesobjectrefr.cpp': 3,
    'src/fallout_shared/tesrace.cpp': 3,
    'src/fallout_shared/tesreactionform.cpp': 2,
    'src/fallout_shared/tesscriptfunctions.cpp': 1,
    'src/fallout_shared/teswater.cpp': 3,
    'src/staging/blk_004e0000_od.cpp': 2,
    'src/staging/blk_005e0000_od.cpp': 3,
    'src/staging/blk_00600000_od.cpp': 1,
    'src/staging/blk_00880000_od.cpp': 1,
}
SETTING = r'((?:g|DAT)_(' + '|'.join(KEYS) + '))'
DECL = re.compile(r'(?m)^(?:extern )?GlobalObject_(?:0045cf30|00709f00) ' + SETTING + r';\n')
READ = re.compile(r'(?<=\*)(?:fnv_[0-9a-f]{8}::)?' + SETTING +
                  r'\.(?:Bool|FUN_00408d60|Call_00408d60|GetLifeStateControlFlag)\(\)')

# These private views share the 00408D60 read, not the rest of their types.
PRIVATE = {
    'src/fallout/ai/actor.cpp': ('Preferences DAT_011d898c', 'MSetting DAT_011df7f8',
                                 'LimbBoolSetting DAT_011df7f8', 'SettingView g_011df7f8',
                                 'R8Setting DAT_011df7f8'),
    'src/fallout/interface/interface.cpp': ('DatHolder DAT_011db620',),
    'src/fallout/magic/magichiteffect.cpp': ('Setting DAT_011df7f8',),
    'src/fallout_shared/tesrace.cpp': ('Setting DAT_011cb99c', 'Setting g_011cb99c'),
    'src/staging/blk_00880000_od.cpp': ('BoolSetting DAT_011df7f8',),
}


def port_bool_settings(s, path):
    if path == 'include/Setting.h':
        return edit(s, '    bool* Bool();',
                    '    static bool* GetBoolValueAddress(Setting* setting);\n    bool* Bool();')
    if path == 'src/generated/global_object_initializers.cpp':
        # The common catalog pass already removes the water displacement owner.
        for key in KEYS:
            if key != '011c7ac4':
                row, = re.findall(r'(?m)^GlobalObject_\w+ g_' + key + r'\([^;\n]*;\n', s)
                s = edit(s, row, '')
    if path == 'src/staging/blk_00440000_od.cpp':
        # The settings unit already owns 00454AF0 (Setting::GetBoolValue).
        return block(s, 'struct GlobalObject_0045cf30\n{\n    unsigned char* Bool();\n'
                     '    unsigned char GetBoolValue();', 'struct FUN_00454b30_class', '')
    if path == 'src/fallout_shared/teswater_work.h':
        return edit(s, 'extern Setting DAT_011c9670, DAT_011c3d40;', 'extern Setting DAT_011c9670;')
    if path == 'src/fallout_shared/teschallenge_decls.h':
        return edit(s, 'extern SettingT<INISettingCollection> DAT_011cb4d4;\n', '')
    if path == 'src/bsshader/shadowscenenode_od_variant_ctxr_variant.cpp':
        return edit(s, 'bool General_bFaceGenTexturing_Get();', '#include "fnv_x86_face_texturing.h"')
    if path not in READS:
        return s
    if path == 'src/fallout_shared/tes.cpp':
        s = block(s, 'struct ReloadBoolSetting\n', 'struct ReloadRuntime\n', '')
        s = edit(s, 'reloadBoolSetting.FUN_00408d60()', '::g_011c3d40.Bool()')
    if path == 'src/fallout_shared/teswater.cpp':
        s = edit(s, 'extern BoolSettingW DAT_011c7c80, DAT_011c7ac4;', 'extern BoolSettingW DAT_011c7c80;')
    if path == 'src/staging/blk_00600000_od.cpp':
        # PC 00605C47 and 00605CB1 both consume AL from 00605D50.
        s = '#include "fnv_x86_face_texturing.h"\n' + edit(
            s, 'unsigned char General_bFaceGenTexturing_Get()', 'bool General_bFaceGenTexturing_Get()')
        s = edit(s, 'return g_011cb99c.Bool()[0];', 'return *g_011cb99c.Bool();')
    # Only the audited stand-ins, not unrelated uses of those class names.
    names = {m[1] for m in DECL.finditer(s)}
    for decl in PRIVATE.get(path, ()):
        s = edit(s, 'extern ' + decl + ';\n', '')
        names.add(decl.split()[-1])
    if path == 'src/fallout_shared/teschallenge.cpp':
        names.add('DAT_011cb4d4')
    if path == 'src/fallout_shared/tescreature.cpp':
        # 008B4D67 tests the general flag; 008B4FFC and 008B5166 use Combat.
        s = edit(s, 'extern GlobalObject_0045cf30 g_011df7f8, g_011df858;\n', '')
        names.update(('g_011df7f8', 'g_011df858'))
    if path.endswith('/teswater.cpp'):
        names.update(('DAT_011c3d40', 'DAT_011c7ac4'))
    s = DECL.sub('', s)
    calls = 0

    def convert(m):
        nonlocal calls
        if m[1] not in names:
            return m[0]
        calls += 1
        return '::g_' + m[2] + '.Bool()'

    s = READ.sub(convert, s)
    if calls != READS[path]:
        raise ValueError(f'{path}: expected {READS[path]} Boolean reads, found {calls}')
    return '#include "fnv_x86_bool_settings.h"\n' + s


# Remaining PC bDebugSaveBuffer tests after the shared catalog migration.
# Count conditions, not declarations; several units have multiple local views.
SAVE_TESTS = {
    'src/fallout/ai/actor.cpp': 3,
    'src/fallout/ai/dialoguepackage.cpp': 3,
    'src/fallout/ai/highprocess.cpp': 3,
    'src/fallout/ai/lowprocess.cpp': 2,
    'src/fallout/ai/middlehighprocess.cpp': 3,
    'src/fallout/ai/playercharacter.cpp': 2,
    'src/fallout/ai/playercharacter_rtti2_variant.cpp': 4,
    'src/fallout/magic/bounditemeffect.cpp': 3,
    'src/fallout/magic/magicballprojectile.cpp': 3,
    'src/fallout_shared/animation.cpp': 6,
    'src/fallout_shared/extradatalist.cpp': 1,
    'src/fallout_shared/extradatalist_rtti2_variant.cpp': 2,
    'src/fallout_shared/inventorychanges.cpp': 6,
    'src/fallout_shared/tempeffects/bstempeffectgeometrydecal.cpp': 3,
    'src/fallout_shared/tempeffects/bstempeffectparticle.cpp': 3,
    'src/fallout_shared/tes.cpp': 3,
    'src/fallout_shared/tesactorbasedata.cpp': 3,
    'src/fallout_shared/tesobjectcell.cpp': 3,
    'src/fallout_shared/tesreactionform.cpp': 1,
    'src/fallout_shared/tesscript.cpp': 3,
    'src/fallout_shared/tesspelllist.cpp': 3,
}
SAVE_DECL = re.compile(r'(?m)^[ \t]*extern (?:\"C\" )?(?:unsigned char|\w+) (?:DAT|g)_011de4e8;\n')
SAVE_IF = re.compile(
    r'(?m)^([ \t]*)if \('
    r'(?:\*(?:\(unsigned char\*\))?(?:fnv_[0-9a-f]+::)?(?:DAT|g)_011de4e8\.(?:Bool|Get|FUN_00408d60)\(\)'
    r'|g_011de4e8\.Bool\(\)\[0\] != 0'
    r'|\*\(\(Detect_00499b90\*\)&DAT_011de4e8\)->FUN_00408d60\(\) != \'\\0\''
    r'|\*\(\(fnv_0048c2e0::Global_011de4e8\*\)&fnv_0048c2e0::DAT_011de4e8\)->FUN_00408d60\(\) != 0'
    r')\)$')


def port_save_debug(s, path):
    if path not in SAVE_TESTS:
        return s
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        s = edit(s, '    using fnv_00554b90::g_011de4e8;\n', '')
    if path == 'src/fallout/ai/highprocess.cpp':
        # SaveDebugFlag modeled the returned byte as const bool&. Both
        # 008FAA84 and 008FB22E test [eax], never the address itself.
        s = edit(s, 'if (DAT_011de4e8.FUN_00408d60())', 'if (*DAT_011de4e8.FUN_00408d60())', 2)
    s, n = SAVE_IF.subn(r'\1if (*::g_011de4e8.Bool())', SAVE_DECL.sub('', s))
    if n != SAVE_TESTS[path]:
        raise ValueError(f'{path}: expected {SAVE_TESTS[path]} save debug reads, found {n}')
    header = '#include "fnv_x86_bool_settings.h"\n'
    return s if header in s else header + s
