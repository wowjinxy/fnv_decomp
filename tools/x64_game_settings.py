"""Use typed game settings for the PC float initializers and GMST consumers."""
from pathlib import Path
import hashlib
import re


TABLE = Path(__file__).with_name('x64') / 'fnv_game_floats.inl'
ROWS = re.findall(r'(?m)^FNV_(GAME|SHARED)_FLOAT\((\d+), ([0-9a-f]{8}),', TABLE.read_text(encoding='ascii'))
if len(ROWS) != 1786:
    raise ValueError('Incomplete PC game float table')

INLINE_FLOATS = {prefix + address for _, index, address in ROWS if int(index) > 1308
                 for prefix in ('DAT_', 'g_')}
OBJECTS = {}
for group, index, address in ROWS:
    target = '::FnvGame::Float' + index
    if int(index) <= 1308:
        OBJECTS['originalRuntimeFloatSetting' + index] = target
    OBJECTS['DAT_' + address] = target
    OBJECTS['g_' + address] = target
OBJECTS['fMoveRunMult'] = OBJECTS['originalRuntimeFloatSetting830']
OBJECTS['Sky_fDaytimeColorExtension'] = OBJECTS['originalRuntimeFloatSetting78']
NAME = r'(?:originalRuntimeFloatSetting\d+|Sky_fDaytimeColorExtension|fMoveRunMult|(?:DAT|g)_011[cd][0-9a-f]{4})'
USE = re.compile(r'(?<![\w.])(?:(?:::)?\b\w+::|::)?(' + NAME + r')\b')
DECL = re.compile(r'(?m)^([ \t]*extern (?:\"C\" )?(?:::)?[\w:]+(?:<\s*(?:::)?GameSettingCollection>)?\s+)'
                  r'(\w+(?:\s*,\s*\w+)*);')
HEADER = '#include "fnv_game_settings.h"\n'


def float_access(source, path):
    # Collapse local shells only for direct setting reads or explicit
    # references to a numbered setting. Leave other address views alone.
    names = {m[1] for m in USE.finditer(source) if m[1] in OBJECTS and (
        m[1] in INLINE_FLOATS or not m[1].startswith(('g_', 'DAT_')) or
        source.startswith(('.Float(', '.Setting_Float_00403e20(', '.GetFloat('), m.end()))}
    if not names:
        return source

    def declaration(match):
        ids = [s.strip() for s in match[2].split(',')]
        if not any(name in names for name in ids):
            return match[0]
        remaining = [s for s in ids if s not in names]
        return match[1] + ', '.join(remaining) + ';' if remaining else ''

    source = DECL.sub(declaration, source)
    # A few units explicitly recast these to a 12-byte local dummy.
    source = re.sub(r'reinterpret_cast<SettingT_GameSettingCollection_[*&]>\(&?(originalRuntimeFloatSetting\d+)\)'
                    r'\s*(?:->|\.)Float\(\)\s*->f', r'(*\1.Float())', source)
    source = re.sub(r'\(\(GlobalObject_0044f440\*\)&(originalRuntimeFloatSetting\d+)\)->FUN_00450410\(\)',
                    r'(*\1.Float())', source)

    def replace(match):
        if match[1] not in names:
            return match[0]
        return OBJECTS[match[1]]

    source = USE.sub(replace, source)
    typed = r'(::FnvGame::Float\d+)'
    source = re.sub(r'\(\(SettingT_GameSettingCollection_\*\)&' + typed + r'\)->Float\(\)\s*->f',
                    r'(*\1.Float())', source)
    source = re.sub(r'\(\((?:FloatSetting|F139Setting|Setting)\*\)&' + typed +
                    r'\)->(?:Setting_Float_00403e20|Float)\(\)(->f)?',
                    lambda m: f'(*{m[1]}.Float())' if m[2] else f'{m[1]}.Float()', source)
    source = re.sub(r'reinterpret_cast<SettingT_GameSettingCollection_\*>\(&' + typed + r'\)->Float\(\)->f',
                    r'(*\1.Float())', source)
    source = re.sub(r'\(\(SettingT_GameSettingCollection_&\)' + typed + r'\)\.Float\(\)->f',
                    r'(*\1.Float())', source)
    source = re.sub(r'Setting_Float_00403e20\(\(float\*\)&' + typed + r'\)', r'(*\1.Float())', source)
    source = re.sub(typed + r'\.GetValue\(\)', r'\1.Float()', source)
    if path.endswith('/playercharacter.cpp'):
        # These calls used a value-returning accessor instead of a float pointer.
        source = re.sub(r'(::FnvGame::Float(?:51[7-9]|52[0-3]|1575))\.Setting_Float_00403e20\(\)(?!\[)',
                        r'(*\1.Float())', source)
    source = re.sub(r'\(\(StatSetting&\)' + typed + r'\)\.Setting_Float_00403e20\(\)->value', r'(*\1.Float())', source)
    source = re.sub(typed + r'\.Setting_Float_00403e20\(\)->value', r'(*\1.Float())', source)
    source = re.sub(typed + r'\.Float\(\)->f', r'(*\1.Float())', source)
    source = re.sub(typed + r'\.(?:GetFloatValue|FUN_00450410)\(\)', r'(*\1.Float())', source)
    source = re.sub(typed + r'\.Call_00403e20\(\)', r'\1.Float()', source)
    if path.endswith('/sleepwaitmenu.cpp'):
        source = source.replace('::FnvGame::Float16.Setting_Float_00403e20(0)', '::FnvGame::Float16.Float()')
    if path.endswith('/vatsmenu.cpp'):
        # 007f5c22: the two extra pushes belong to the enclosing area
        # query, not the nested no-argument float accessor.
        start = source.index('    if (((GlobC*)DAT_011dea3c)->TESObjectREFR_GetWorldSpace())')
        end = source.index('    TargetEntryList* pCurNode2', start)
        source = '#include "fnv_reference_query.h"\n' + source[:start] + '''    FnvArea::Around(reinterpret_cast<::TESObjectREFR*>(DAT_011dea3c),
                    *::FnvGame::Float101.Float() * *::FnvGame::Float87.Float(),
                    [](::TESObjectREFR* item, void*) {
                        return VATSMenu_FilterDestructibleObjects(reinterpret_cast<FUN_00452370_shell*>(item));
                    }, DAT_011dea3c);
''' + source[end:]
    if path.endswith('/blk_00920000_od.cpp'):
        source = source.replace('static_cast<FloatOptionWriter&>(::FnvGame::Float249).ProcessAndReturnValue_004ed780(0.f);',
                                '*::FnvGame::Float249.Float() = 0.f;')
    if path.endswith('/blk_00640000_od.cpp'):
        # 00643ef8 calls slot 3 of the ActorValueOwner supplied by the
        # derived-value registry, not a setting collection.
        source = source.replace('AiFormulas_AVDeriveUnarmedDamage(GameSettingCollection* apActor, int aiWhich)',
                                'AiFormulas_AVDeriveUnarmedDamage(ActorValueOwner* apActor, ActorValue::Index aiWhich)')
        source = source.replace('apActor->GetFloat(0x2d)', 'apActor->GetCurrentActorValue((ActorValue::Index)0x2d)')
    return HEADER + source


def port_game_settings(source, path):
    if path == 'src/fallout_shared/actionpoints.cpp':
        # PC 0066dda0 passes the owned fActionPointsRestoreRate object
        # (011d5ff4) to 00403e20 and reads the returned float address.
        # Native Float1786 is its existing typed registry owner.
        old_header = '#include "../../include/SettingT_GameSettingCollection_.h"'
        old_extern = 'extern SettingT_GameSettingCollection_ fActionPointsRestoreRate;'
        old_return = '    return fActionPointsRestoreRate.Float()->f;'
        if (hashlib.sha256(source.encode('latin1')).hexdigest() !=
                '4a55886db42e3328f2af1be0c1add543fdf04013f72aa2ca4896ec8e884a7096'
                or any(source.count(text) != 1 for text in (old_header, old_extern, old_return))):
            raise ValueError('Unexpected ActionPoints::GetActionPoints native setting context')
        return (source.replace(old_header, '#include "fnv_game_settings.h"', 1)
                .replace(old_extern, '', 1)
                .replace(old_return, '    return *::FnvGame::Float1786.Float();', 1))
    if path == 'src/generated/global_object_initializers.cpp':
        # The fldz/fld1 subset now lives alongside the other game floats.
        return re.sub(r'(?m)^GlobalObject_0040e0b0 g_([0-9a-f]+)\(g_\1_arg0, [01]\.0f\);',
                      lambda m: '' if 'g_' + m[1] in INLINE_FLOATS else m[0], source)
    if path.endswith('/blk_00640000_od_ctx_variant.cpp'):
        source = re.sub(r'(?m)^GlobalObject_0040e0b0 (g_[a-f0-9]+);',
                        lambda m: '' if m[1] in INLINE_FLOATS else m[0], source)
    if path.startswith('src/staging/blk_00e40000_o2'):
        # This literal (1.1f) is also used by four matching units.
        source = source.replace('__declspec(selectany) extern const float runtimeFloatSettingDefault1085 = 1.1f;',
                                'extern const float runtimeFloatSettingDefault1085;')
    if path.endswith('.cpp') and 'runtimeFloatSettingDefault' in source:
        # Local namespaces and C linkage are matching artifacts. These
        # callers read the original literal, not the overridable setting.
        source = source.replace('    using fnv_007bf480::runtimeFloatSettingDefault898;', '')
        source = source.replace('_runtimeFloatSettingDefault38', 'runtimeFloatSettingDefault38')
        decl = re.compile(r'(?m)^extern (?:"C" )?(?:const )?float (?:const )?(runtimeFloatSettingDefault\d+);')
        literals = sorted(set(decl.findall(source)))
        source = ''.join('extern const float ' + name + ';\n' for name in literals) + decl.sub('', source)
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        start = source.index('namespace s54da20 {')
        end = source.index('namespace fnv_0054db50 {', start)
        source = source[:start] + source[end:] + '\n#include "fnv_reference_query.inl"\n'
    if path == 'src/fallout_shared/tesworldspace.cpp':
        start = source.index('struct WorldSpaceRadiusMethods : public TESWorldSpace')
        end = source.index('struct QueryPoint2', start)
        source = source[:start] + source[end:]
    if path == 'src/fallout/ai/highprocess.h':
        return HEADER + source.replace('*originalRuntimeFloatSetting244.Float()', '*::FnvGame::Float244.Float()')
    if path == 'include/GameSettingCollection.h':
        return '#pragma once\n#include "SettingT_GameSettingCollection_.h"\n#include "SettingCollectionMap.h"\n' + HEADER
    if path == 'src/generated/setting_float_initializers.cpp':
        return '#include "fnv_game_float_objects.inl"\n'
    if path == 'src/fallout_shared/settings/xgamesetting.h':
        return HEADER + 'GameSettingCollection* GetGameSettingCollection() { return GameSettingCollection::Instance(); }\n'
    if path == 'src/fallout_shared/settings/xgamesetting.cpp':
        start = source.index('// Reads a DATA chunk')
        end = source.index('// @fnv 0x004f89a0', start)
        return '#include "fnv_game_setting_data.h"\n' + source[:start] + '''bool GameSettingCollection::ReadSetting(Setting& setting)
{
    return pFile && FnvGame::ReadValue(*pFile, setting);
}

bool GameSettingCollection::ReadSetting(TESFile* file, const char* key)
{
    pFile = file;
    auto* value = SettingCollectionMap_Setting_GetPtr(key);
    const bool result = value && ReadSetting(*value);
    Close();
    return result;
}

''' + source[end:]
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        start = source.index('        if (file->GetChunkID() == 0x44494445)', source.index('AutoMemContext settingsMemory('))
        end = source.index('        return true;', start)
        source = '#include "fnv_game_setting_data.h"\n' + source[:start] + '        FnvGame::ReadRecord(*file);\n' + source[end:]
    if path == 'src/unmapped/setting.cpp':
        # Replaced by the typed 0040c150 SettingT constructor.
        source = source[:source.index('struct FUN_0040e0b0\n')] + source[source.index('struct FUN_0040e130\n'):]
    if path == 'src/fallout/ai/movement/actormover.cpp':
        # Replaced by the typed 0040e0b0 constructor.
        source = source[:source.index('struct FUN_0040e130\n')] + source[source.index('// @fnv 0x009daf80'):]
    if path.endswith('/racesexmenu.cpp'):
        source = source.replace('SettingT_GameSettingCollection_* setting = 0;', 'Setting* setting = nullptr;')
        source = source.replace('SettingT_GameSettingCollection_* valueSetting = 0;', 'Setting* valueSetting = nullptr;')
        source = source.replace('            apChangedSlider->RaceSexMenu_MenuOption_SetDisplay(setting->String());\n'
                                '            RaceSexMenu_SetHairColorSliders(*(int*)valueSetting->Int());',
                                '            if (setting && valueSetting) {\n'
                                '                apChangedSlider->RaceSexMenu_MenuOption_SetDisplay(setting->String());\n'
                                '                RaceSexMenu_SetHairColorSliders(*valueSetting->Int());\n            }')
    if 'GameSettingCollection::fLeveledLockMult.Float()->f' in source:
        source = source.replace('GameSettingCollection::fLeveledLockMult.Float()->f', '(*originalRuntimeFloatSetting10.Float())')
    if path.endswith('.cpp') and ('originalRuntimeFloatSetting' in source or 'fMoveRunMult' in source
                                 or 'Sky_fDaytimeColorExtension' in source or 'DAT_011c' in source
                                 or 'DAT_011d' in source or 'g_011c' in source or 'g_011d' in source):
        return float_access(source, path)
    return source
