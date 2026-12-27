"""Unify the native PC game integer and string setting users."""
from pathlib import Path
import re

_VALUES = Path(__file__).with_name('x64').joinpath('fnv_game_values.inl').read_text(encoding='ascii')
KEYS = dict(re.findall(r'^FNV_GAME_(?:INT|STRING)\(([0-9a-f]{8}), "(\w+)"', _VALUES, re.M))
if len(KEYS) != 1666:
    raise ValueError('Incomplete native integer/string settings')
LOCK_LEVELS = {key: addr for addr, key in KEYS.items() if key.startswith('iLockLevelMax')}
NAME = r'(?:DAT_|g_)011[cd][a-f0-9]{4}'
ADDRESS = re.compile(r'\b(?:DAT_|g_)(011[cd][a-f0-9]{4})\b')
DECLARATION = re.compile(r'\bextern\s+(?:"C"\s+)?(?:(?:const|unsigned)\s+)?(?:::)?[\w:]+\*?(?:<\s*(?:::)?GameSettingCollection>)?\s+'
                         r'(\w+(?:\s*,\s*\w+)*);')
USE = re.compile(r'(?<![\w.])(?:(?:::)?\b\w+::|::)?(' + NAME + r')\b')
HEADER = '#include "fnv_game_values.h"\n'
VALUE = r'(::FnvGame::Value_\w+)'
LABELS = {'011d51d0', '011d5730', '011d5240', '011d51b0', '011d5268', '011d52f0', '011d5130',
          '011d5168', '011d5178', '011d5160'}

def indexed_labels(source, path):
    if path.endswith('/actor.cpp'):
        start = source.index('namespace fnv_00707330 {')
        end = source.index('}  // namespace fnv_00707330', start)
        source = source[:start] + '''int __cdecl Interface_MatchTextReplaceConstantToGameSettings(const char* text)
{
    return FnvGame::MatchAction(text);
}
''' + source[end + len('}  // namespace fnv_00707330'):]
    if path.endswith('/blk_00700000_od.cpp'):
        source = source.replace('InventoryMenuSetting* setting = 0;', '::Setting* setting = nullptr;')
        source = source.replace('setting->name', 'setting->Name()')
        source = source.replace(
            'setting = DAT_011d5268[reinterpret_cast<FUN_00703be0_Class*>(g_osGlobals->Main_GetControls())->GetByteAt(aiIndex, 3)];',
            'const unsigned key = reinterpret_cast<FUN_00703be0_Class*>(g_osGlobals->Main_GetControls())->GetByteAt(aiIndex, 3);\n'
            '        if (key < 34) setting = DAT_011d5268[key];')
    if path.endswith('/startmenu.cpp'):
        source = re.sub(r'g_011d5730\[unk1c8\]\s*->FUN_00403df0\(1\)', 'g_011d5730[unk1c8]->String()', source)
    for addr in LABELS:
        suffix = r'(?:DAT_|g_)' + addr
        if addr not in source:
            continue
        source = re.sub(r'(?m)^extern \w+\* ' + suffix + r'(?:\[\])?;\n', '', source)
        expr = f'::FnvGame::LabelTable<0x{addr}>()'
        if addr in ('011d5168', '011d5178'):
            expr += '[0]'
        source = re.sub(r'\b(?:InventorySelection::)?' + suffix + r'\b', expr, source)
    return HEADER + source


def port_game_values(source, path):
    if path in ('src/generated/global_object_initializers.cpp', 'src/generated/global_object_initializers2.cpp'):
        return re.sub(r'(?m)^(?:GlobalObject2?_0040c150|SettingT<GameSettingCollection>) \w+\(g_([a-f0-9]+)_arg0, [^;]+;',
                      lambda m: '' if m[1] in KEYS else m[0], source)
    if path.endswith(('/blk_005e0000_od.cpp', '/blk_005e0000_od_ctx_variant.cpp')):
        source = source.replace('int* TESCreature_GetSoundLevelValue()', 'int TESCreature_GetSoundLevelValue()')
        source = source.replace('int* FUN_005fbeb0_shell::TESCreature_GetSoundLevelValue()\n{\n    int* result',
                                'int FUN_005fbeb0_shell::TESCreature_GetSoundLevelValue()\n{\n    int result')
    if path.endswith('/blk_00600000_od.cpp'):
        source = source.replace('g_011cbbaec', 'g_011cbaec')  # immediate at 006167e7
    if not path.endswith('.cpp'):
        return source
    if path == 'src/bsmenu/xuserinterface.cpp':
        source = source.replace('extern SettingBool DAT_011deb3c;', '')
        source = source.replace('*DAT_011deb3c.Bool()', '::g_011deb3c.GetBoolValue()')
        source = '#include "fnv_setting_globals.h"\n' + source
    if path.endswith('/falloutradio.cpp'):
        source = source.replace('extern SettingT_GameSettingCollection_ DAT_011dd5cc;', '')
        source = source.replace('DAT_011dd5cc.Int()->u', '::g_011dd5cc.GetUInt()')
        source = '#include "fnv_setting_globals.h"\n' + source
    if any(addr in source for addr in LABELS):
        source = indexed_labels(source, path)
    if 'GameSettingCollection::iLockLevelMax' in source:
        for key, addr in LOCK_LEVELS.items():
            source = source.replace('GameSettingCollection::' + key + '.Int()->i', f'*g_{addr}.Int()')
    if 'TESObjectCELL_sDefaultCellName' in source:
        source = source.replace('TESObjectCELL_sDefaultCellName', 'g_011ca130')
    if not any(token in source for token in ('DAT_011c', 'DAT_011d', 'g_011c', 'g_011d')):
        return source
    names = {m[0] for m in ADDRESS.finditer(source) if m[1] in KEYS}
    if not names:
        return source
    def declaration(m):
        ids = [s.strip() for s in m[1].split(',')]
        if names.isdisjoint(ids):
            return m[0]
        keep = [s for s in ids if s not in names]
        return m[0][:m.start(1)-m.start()] + ', '.join(keep) + ';' if keep else ''

    source = DECLARATION.sub(declaration, source)
    source = re.sub(r'(?m)^\s*(?:using \w+::|GlobalObject2_0040c150 )(' + NAME + r');',
                    lambda m: '' if m[1] in names else m[0], source)
    source = USE.sub(lambda m: '::FnvGame::Value_' + m[1][-8:] if m[1] in names else m[0], source)
    # Matching wrappers read the same Setting base through a variety of
    # unrelated class names. Drop those casts before adapting the accessors.
    source = re.sub(r'(?:\(\(\w+\*\)|reinterpret_cast<\w+\*>\()&' + VALUE +
                    r'\)->(Int|Setting_Int|String|GetString|GetMenuTitle|FUN_00403df0|FUN_004c69f0|IsDLCAvailable)\(',
                    r'\1.\2(', source)
    source = re.sub(r'\(\(InterfaceSettingAccess&\)' + VALUE + r'\)\.FUN_00403df0\(1\)', r'\1.String()', source)
    if path.endswith('/levelupmenu.cpp'):
        source = re.sub(r'TileF\* (f44|f48|f4c);', r'::Tile* \1;', source)
        source = source.replace('(int)::FnvGame::Value_', '::FnvGame::Value_')
    if path.endswith('/containermenu.cpp'):
        source = source.replace('BSsprintf(msgtext, 260, DAT_01012058,',
                                'std::snprintf(msgtext, sizeof msgtext, "%s %s",')
        source = source.replace('(int)::FnvGame::Value_011d2628.String()', '::FnvGame::Value_011d2628.String()')
        source = '#include <cstdio>\n' + source
    # A generic Get() can also return int*, e.g. iPlayerCustomClass
    # at 009586AE. Resolve these before the text-only accessors.
    source = re.sub(r'::FnvGame::Value_([0-9a-f]{8})\.Get\(\)',
                    lambda m: m[0][:-5] + ('Int()' if KEYS[m[1]].startswith('i') else 'String()'), source)
    source = re.sub(VALUE + r'\.(?:GetMenuTitle|GetStr|Get|FUN_00403df0|IsContentAvailable|IsDLCAvailable)\(1?\)',
                    r'\1.String()', source)
    source = re.sub(VALUE + r'\.(?:GetSetting|GetCount|pointer)\(\)', r'\1.Int()', source)
    source = re.sub(VALUE + r'\s*\.(?:Setting_Int|Int)\(\)\s*->[iv]\b', r'(*\1.Int())', source)
    source = source.replace('*(int*)&::FnvGame::Value_011cfd7c.Int()->f', '*::FnvGame::Value_011cfd7c.Int()')
    if path.endswith('/tes.cpp'):
        source = source.replace('NiNode* LoadFile(char*, int, bool, bool, bool, bool);',
                                'NiNode* LoadFile(const char*, int, bool, bool, bool, bool);')
    source = re.sub(r'Setting_Int\(&' + VALUE + r'\)', r'(*\1.Int())', source)
    source = re.sub(r'static_cast<const StartMenu&>\(' + VALUE + r'\)\.GetMenuTitle\(\)', r'\1.String()', source)
    source = re.sub(r'reinterpret_cast<(?:Setting|SettingT_GameSettingCollection_|DownloadableContentManager)\*>\(&'
                    + VALUE + r'\)->(?:String|FUN_00403df0|IsDLCAvailable)\(\)', r'\1.String()', source)
    source = re.sub(r'\(&' + VALUE + r'\)->GetValuePtr\(\)', r'\1.Int()', source)
    source = re.sub(r'reinterpret_cast<(?:SettingT_GameSettingCollection_|FUN_006833b0_cf)\*>\(&' +
                    VALUE + r'\)->(?:Setting_Int|Int)\(\)', r'\1.Int()', source)
    if path.endswith('/caravanmenu.cpp'):
        source = re.sub(r'reinterpret_cast<TileNode\*\*>(?=.*->Tile_Set_00a01350.*::FnvGame::Value_)',
                        'reinterpret_cast<::Tile**>', source)
    if path.endswith('/mapmenu.cpp'):
        source = source.replace('SettingT_GameSettingCollection_* pRepTitles', '::Setting* pRepTitles')
    if path.endswith('/blk_00600000_od.cpp'):
        source = source.replace('const StartMenu* menuTable', '::Setting* menuTable')
        source = source.replace('menuTable[column][row]->GetMenuTitle()', 'menuTable[column][row]->String()')
    if path.endswith('/package.cpp'):
        source = source.replace('extern "C" void __cdecl QueueUIMessage(int, int, int, int, float, int);', '')
        source = 'bool __cdecl QueueUIMessage(const char*, int, const char*, const char*, float, bool);\n' + source
    if path.endswith('/actor.cpp'):
        # The CRT format at 01012058 is "%s %s"; don't narrow either address.
        source = source.replace(
            'KillSupport::FUN_00ec623a(buf, &KillSupport::DAT_01012058, ((KillSupport::This55*)this)->TESObjectREFR_GetFullName(),',
            'std::snprintf(buf, sizeof buf, "%s %s", static_cast<const char*>(((KillSupport::This55*)this)->TESObjectREFR_GetFullName()),')
        source = '#include <cstdio>\n' + source
    return HEADER + source
