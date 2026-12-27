"""Win32 Setting::Bool migration (E403). Keep x64 registration unchanged."""
from pathlib import Path
import re

from x86_doors import block, edit


CATALOG = Path(__file__).with_name('x64') / 'fnv_x86_bool_settings.inl'
KEYS = re.findall(r'(?m)^FNV_SETTING\(([0-9a-f]{8}),', CATALOG.read_text(encoding='ascii'))
READS = {
    'src/fallout/ai/alarmpackage.cpp': 6,
    'src/fallout/ai/backuppackage.cpp': 3,
    'src/fallout/ai/baseprocess.cpp': 3,
    'src/fallout/ai/fleepackage.cpp': 3,
    'src/fallout/ai/lowprocess.cpp': 1,
    'src/fallout/dialogue/menutopic.cpp': 3,
    'src/fallout/interface/menus/hudmainmenu.cpp': 2,
    'src/fallout/interface/menus/racesexmenu.cpp': 1,
    'src/fallout/magic/activeeffect.cpp': 3,
    'src/fallout/misc/taskqueueinterface.cpp': 1,
    'src/fallout_shared/distant terrain system/bgsterrainmanager.cpp': 4,
    'src/fallout_shared/magic/effectsettingcollection.cpp': 1,
    'src/fallout_shared/tes.cpp': 2,
    'src/fallout_shared/tesactorbase.cpp': 3,
    'src/fallout_shared/tesconditionfunctions.cpp': 1,
    'src/fallout_shared/tesobjectrefr.cpp': 3,
    'src/fallout_shared/tesreactionform.cpp': 2,
    'src/fallout_shared/tesscriptfunctions.cpp': 1,
    'src/fallout_shared/teswater.cpp': 3,
    'src/staging/blk_004e0000_od.cpp': 2,
    'src/staging/blk_005e0000_od.cpp': 3,
    'src/staging/blk_00600000_od.cpp': 1,
}
SETTING = r'((?:g|DAT)_(' + '|'.join(KEYS) + '))'
DECL = re.compile(r'(?m)^(?:extern )?GlobalObject_(?:0045cf30|00709f00) ' + SETTING + r';\n')
READ = re.compile(r'(?<=\*)(?:fnv_[0-9a-f]{8}::)?' + SETTING +
                  r'\.(?:Bool|FUN_00408d60|GetLifeStateControlFlag)\(\)')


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
