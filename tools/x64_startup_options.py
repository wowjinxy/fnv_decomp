"""Native Start Menu options, shared by the Win32 and x64 builds."""

import re
from pathlib import Path

from x64_startup_tasks import replace_region

STAGING = 'src/staging/blk_007c0000_od.cpp'
# Only the string-backed game settings referenced by CreateMenuElements.
_stage = (Path(__file__).resolve().parents[1] / STAGING).read_text(encoding='utf-8', errors='replace')
_settings = re.findall(r'extern Mgr DAT_([a-f0-9]{8});', _stage)
LABELS = sorted(set(_settings) - {'011dab50', '011dab88', '011daad0', '011dabcc'})
LABEL_PATTERN = r'g_(?:' + '|'.join(LABELS) + r')\b'
del _stage, _settings

# Address keys come from the callback operands in the matching recipe.
CHOICES = {
    '007d0440': 'fnv_007d0440::StartMenu_ChooseContinue_OOS_Callback',
    '007d0490': 'fnv_007d0490::StartMenu_ChooseNew',
    '007d06c0': 'StartMenu_ChooseSave',
    '007d0680': 'fnv_007d0680::StartMenu_ChooseLoad',
    '007d0700': 'fnv_007d0700::StartMenu_ChooseSettings',
    '007d0770': 'ShowSelectedMenuMessage',
    '007d04d0': 'fnv_007d04d0::StartMenu_ChooseCrew',
    '007d0550': 'PopulateFileList',
    '007d0a10': 'fnv_007d0a10::StartMenu_ChooseQuit',
    '007d0d40': 'fnv_007d0d40::StartMenu_ChooseGameplay',
    '007d0d70': 'fnv_007d0d70::StartMenu_ChooseDisplay',
    '007d0dc0': 'fnv_007d0dc0::StartMenu_ChooseAudio',
    '007d0df0': 'fnv_007d0df0::StartMenu_ChooseControls',
    '007d32b0': 'StartMenu_ConfirmNewGame',
    '007d3190': 'HandleSaveLoadMenuAction',
    '007d3470': 'StartMenu_ConfirmLoadGame',
    '007d3620': 'StartMenu_ConfirmDeleteGm',
    '007d0e40': 'StartMenu_ChooseBack',
    '007d0bf0': 'fnv_007d0bf0::MenuButton_ConfirmExitGame',
    '007d0c50': 'fnv_007d0c50::StartMenu_ChooseActionMap',
    '007d35c0': 'StartMenu_ConfirmSaveGame',
    '007d0a70': 'StartMenu_ChooseMainMenu',
}

CHANGES = {
    '007d1260': 'fnv_007d1260::SettingsMenu_ToggleKillCamMode',
    '007d13a0': 'fnv_007d13a0::SettingsMenu_ToggleHardcore',
    '007d11d0': 'SettingsMenu_Difficulty',
    '007d1510': 'SettingsMenu_SaveOnRest',
    '007d1570': 'fnv_007d1570::SettingsMenu_SaveOnWait',
    '007d15d0': 'fnv_007d15d0::SettingsMenu_SaveOnTravel',
    '007d16f0': 'fnv_007d16f0::SettingsMenu_TrueIronSights',
    '007d19c0': 'SettingsMenu_Brightness',
    '007d1750': 'fnv_007d1750::SettingsMenu_HUDOpacity',
    '007d1840': 'UpdateColorSlotIndex',
    '007d1900': 'fnv_007d1900::ApplyOrSyncColorSlot',
    '007d1b40': 'SettingsMenu_TextureSize',
    '007d1bb0': 'fnv_007d1bb0::SyncOptionWithSettings',
    '007d1d10': 'fnv_007d1d10::SettingsMenu_ItemFade',
    '007d1e60': 'fnv_007d1e60::SyncUserOptionSetting',
    '007d1fb0': 'fnv_007d1fb0::SyncUserOptionSlider',
    '007d20f0': 'fnv_007d20f0::SettingsMenu_ShadowFade',
    '007d2250': 'SettingsMenu_LightFade',
    '007d23b0': 'SettingsMenu_SpecularityFade',
    '007d2510': 'fnv_007d2510::SettingsMenu_ObjectLODFade',
    '007d2650': 'fnv_007d2650::SyncOptionValue',
    '007d1440': 'UpdateSaveOptionsMenu',
    '007d1630': 'SettingsMenu_ToggleDialogueSubtitles',
    '007d1690': 'SettingsMenu_GeneralSubtitles',
    '007d2790': 'fnv_007d2790::SettingsMenu_MasterVolume',
    '007d29d0': 'fnv_007d29d0::SettingsMenu_MusicVolume',
    '007d28b0': 'SettingsMenu_FootstepsVolume',
    '007d2af0': 'fnv_007d2af0::SettingsMenu_VoiceVolume',
    '007d2c10': 'fnv_007d2c10::SettingsMenu_EffectsVolume',
    '007d2d30': 'fnv_007d2d30::SettingsMenu_RadioVolume',
    '007d2e50': 'UpdateMenuSaveOptions',
    '007d2eb0': 'fnv_007d2eb0::SyncSliderWithSetting',
    '007d2fc0': 'fnv_007d2fc0::UpdateSaveOption',
    '007d30e0': 'StartMenu_SetRumble',
}


def port_labels(source, path):
    if path == 'src/fallout/interface/menus/statsmenu.cpp':
        return port_confirmation(source)
    if path == 'src/fallout/misc/saveload/bgssaveloadmanager.cpp':
        source = source.replace('extern GlobalObject_0040c150 g_011d2100, g_011d34f8, g_011d3684;',
                                'extern GlobalObject_0040c150 g_011d2100;\n'
                                'extern SettingT<GameSettingCollection> g_011d34f8, g_011d3684;')
        for key in ('g_011d34f8', 'g_011d3684'):
            source = source.replace('reinterpret_cast<SettingT_GameSettingCollection_*>(&' + key + ')->String()',
                                    key + '.GetString()')
        return '#include "SettingT.h"\n' + source
    if path == 'include/original_global_object_initializers.h':
        return '#include "SettingT.h"\n' + re.sub(r'extern GlobalObject_0040c150 (' + LABEL_PATTERN + r');',
                      r'extern SettingT<GameSettingCollection> \1;', source)
    if path == 'include/SettingCollectionMap.h':
        return source.replace('virtual void vfn_8();', 'virtual void vfn_8(T* setting);')
    if path == 'include/SettingT.h':
        return source.replace('    SettingT(const char* key, char* value);\n    virtual ~SettingT();\n    static GameSettingCollection*',
                              '    SettingT(const char* key, char* value);\n    SettingT(const char* key, const char* value);\n'
                              '    virtual ~SettingT();\n    static GameSettingCollection*')
    if path != 'src/generated/global_object_initializers.cpp':
        return source
    source = re.sub(r'(?m)^GlobalObject_0040c150 (' + LABEL_PATTERN + ')', r'SettingT<GameSettingCollection> \1', source)
    source = re.sub(r'(?m)^GlobalObject_007(?:d9f90|da010) g_011dab(?:88|50);\n', '', source)
    # Native GameSettingCollection owns construction and teardown.
    return '#include "GameSettingCollection.h"\n' + source


def port_confirmation(source):
    # 007d49a0 was grouped with StatsMenu but uses StartMenu's third list,
    # confirmation container (tile 7) and warning (tile 20).
    return replace_region(source, 'struct OptSI\n{', '// Supplemental entry points absent', '''
#include "fnv_native_menu_options.h"

void StartMenu::ShowConfirmation(int modes, int x, int y, int width, bool warning)
{
    auto& list = m_kThirdOptionListBox;
    list.RemoveAll();
    list.SetEnabled(true);
    FadeOptionTile(7, true, static_cast<int>(0x80000000u), -1.0f);
    auto* container = m_pTiles[7];
    auto* parent = container ? container->GetParent() : nullptr;
    if (!parent)
        return;
    container->Set(0xfa1, x - parent->GetTotalFloat(), true);
    container->Set(0xfa2, y - parent->GetScreenY(), true);
    container->Set(0xfb1, static_cast<unsigned>(width));
    if (m_pTiles[20])
        m_pTiles[20]->Set(0xfa3, static_cast<int>(warning));
    for (const auto& option : FnvOptions::Choices()) {
        if (!option->IsForModes(modes))
            continue;
        if (Tile* tile = list.AddItem(option.get(), nullptr, nullptr, nullptr)) {
            tile->Set(0xfc4, option->pDisplayText, true);
            tile->SetName(option->pDisplayText);
        }
    }
}

''')


def wire_confirmation(source):
    source = replace_region(source, 'struct OptionPlacement : StartMenu\n{', '// @fnv 0x007d48a0')
    source = replace_region(source, 'struct S007d4950\n{', '// @fnv 0x007d4950')
    source = source.replace('OptionPlacement::StartMenu_PopulateConfirmationListBox(void* aiModes,',
                            'StartMenu::ShowConfirmation(int aiModes,')
    source = source.replace('S007d4950::StartMenu_PopulateConfirmationListBox(', 'StartMenu::ShowConfirmation(')
    source = source.replace('StartMenu_PopulateConfirmationListBox(aiModes,', 'ShowConfirmation(aiModes,')
    source = source.replace('static_cast<OptionMenuOperations*>(DAT_011daac0)->StartMenu_PopulateConfirmationListBox(',
                            'DAT_011daac0->ShowConfirmation(')
    source = source.replace('((S7d8*)DAT_011daac0)->StartMenu_PopulateConfirmationListBox((void*)',
                            'reinterpret_cast<StartMenu*>(DAT_011daac0)->ShowConfirmation(')
    source = source.replace('        StartMenu_PopulateConfirmationListBox(\n', '        ShowConfirmation(\n')
    source = replace_region(source, 'namespace fnv_007d61e0 {', '// @fnv 0x007d61e0')
    source = source.replace('}  // namespace fnv_007d61e0', '')
    start = source.index('void FUN_007d61e0_shell::FadeTile(')
    end = source.index('\n}', start)
    body = source[start:end].replace('FUN_007d61e0_shell::FadeTile', 'StartMenu::FadeOptionTile')
    body = body.replace('DAT_0101e568', '255.0f')
    source = source[:start] + body + source[end:]
    source = source.replace('    void FadeTile(int, int, unsigned int, float);',
                            '    void FadeTile(int index, int show, unsigned trait, float time) {'
                            ' FadeOptionTile(index, show != 0, static_cast<int>(trait), time); }', 1)
    return source


def port_menu_creation(source):
    source = source.replace('void* __cdecl Tile_AddUserTrait(const char*, int);', 'int __cdecl Tile_AddUserTrait(const char*, int);')
    source = source.replace('ourMemset(m_pTiles, 0, 0x5c);', 'for (auto& tile : m_pTiles) tile = nullptr;')
    for key, field in (('1bc', 'saveTile'), ('1c0', 'loadTile'), ('1c4', 'continueTile'),
                       ('1cc', 'rumbleTile'), ('1b0', 'selectedSave'), ('1b4', 'brightnessOption'),
                       ('1d0', 'optionTrait')):
        source = source.replace('    unk' + key + ' = ', '    ' + field + ' = ')
    begin = source.index('class Mgr\n{')
    end = source.index('struct BookInterface\n{', begin)
    body = source[source.index('// @fnv 0x007cc6e0', begin):end]
    declarations = ['#include "fnv_native_menu_options.h"', '#include "SettingT.h"', '#include <string>', '#include <cctype>',
                    'void StartMenu_DestroyMenuElements();']
    declarations += ['extern SettingT<GameSettingCollection> g_' + key + ';' for key in LABELS]
    for mapping, args in ((CHOICES, ''), (CHANGES, 'StartMenu::UserOption*')):
        for key, function in mapping.items():
            name, _, func = function.rpartition('::')
            decl = 'void __cdecl ' + func + '(' + args + ');'
            declarations.append('namespace ' + name + ' { ' + decl + ' }' if name else decl)
            body = body.replace('DAT_' + key, '&' + function)
    body = replace_region(body, '    if (!DAT_011dabcc.', '    StartMenu_DestroyMenuElements();', '''
    static std::string first, second;
    if (first.empty()) {
        auto upper = [](const char* value) {
            std::string label(value ? value : "");
            for (auto& ch : label)
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            return label;
        };
        first = upper(g_011d4630.GetString());
        second = upper(g_011d4354.GetString());
    }
''')
    body = body.replace('DAT_011daad0.Modelloader_GetReferencedThis()', 'second.c_str()')
    body = body.replace('DAT_011dabcc.Modelloader_GetReferencedThis()', 'first.c_str()')
    body = re.sub(r'DAT_(011\w+)\.FUN_(?:004c69f0|00403df0)\(\)', r'g_\1.GetString()', body)
    body = re.sub(r'DAT_011dab88\.FUN_007cb2e0\(new FUN_007ce620\(([^;]+)\)\);', r'FnvOptions::AddChoice(\1);', body)
    body = re.sub(r'DAT_011dab50\.FUN_007cb2e0\(new FUN_007d6350\(([^,]+), ([^,]+), (\w+), (\w+), (\w+), (\w+)([^;]*)\)\);',
                  r'FnvOptions::AddSetting<\4, \5>(\1, \2, \3, \6\7);', body)
    if 'DAT_' in body or body.count('FnvOptions::AddChoice(') != 23 or body.count('FnvOptions::AddSetting<') != 34:
        raise ValueError('Check StartMenu::CreateMenuElements: menu callback or label not covered')
    return source[:begin] + '\n'.join(declarations) + '\n' + body + source[end:]


def port_option_callbacks(source):
    # Limit each substitution to its original function body. The same field
    # names and address constants occur in unrelated parts of the matching TU.
    values = {
        'iVal': 'f14|a|field_14|iValue|index|iIsModal|i14|iOptionId|state',
        'iDefaultVal': 'f18|b|field_18|iSelected|defaultIndex|iMenuThickness|i18|iDefaultValue|mode',
        'iNumSettings': 'ItemUpdateArray|count|ui20|uiNumStates|uiNumValues',
    }
    for address, func in CHANGES.items():
        if func == 'SettingsMenu_TextureSize':
            continue  # Already typed in startmenu.cpp; still registered through CHANGES.
        start = source.index('// @fnv 0x' + address)
        pos = source.index(func.split('::')[-1] + '(', start) + len(func.split('::')[-1]) + 1
        close = source.index(')', pos)
        end = source.index('\n}', close)
        var = source[pos:close].split()[-1]
        body = source[close:end]
        body = re.sub(r'\(\(\w+\*\)' + var + r'\)->', var + '->', body)
        for offset, field in (('14', 'iVal'), ('18', 'iDefaultVal'), ('20', 'iNumSettings')):
            body = re.sub(r'\*\((?:unsigned )?int\*\)\((?:\(char\*\))?' + var + r' \+ 0x' + offset + r'\)',
                          var + '->' + field, body)
        for key, aliases in values.items():
            body = re.sub(r'\b' + var + '->(?:' + aliases + r')\b', var + '->' + key, body)
        body = body.replace(var + '[5]', var + '->iVal').replace(var + '[6]', var + '->iDefaultVal')
        source = source[:pos] + 'StartMenu::UserOption* ' + var + body + source[end:]
    return source


def port_option_storage(source):
    source = replace_region(source, 'struct FUN_007ce620\n{', 'namespace fnv_007d67b0 {')
    source = replace_region(source, 'struct StartmenuOffset08View\n{', 'struct GlobalObject_007da090\n{',
                            '#include "fnv_native_menu_options.h"\n')
    source = replace_region(source, 'struct StartMenuEntryStandIn\n{', 'extern GlobalObject_007da090 g_011daae0;')
    source = replace_region(source, '    for (unsigned int i = 0; i < g_011dab88.GetFlags();',
                            '    g_011daae0.FUN_007d8e20(true);',
                            '    FnvOptions::Choices().clear();\n    FnvOptions::Settings().clear();\n')
    source = replace_region(source, 'namespace fnv_007d3aa0 {', 'struct StartMenu_Wrap : StartMenu\n{',
                            'void __cdecl SettingsMenu_Brightness(StartMenu::UserOption*);\nnamespace fnv_007d3aa0 {\n')
    source = replace_region(source, '    StartMenu_SetFlag(FLAG_SAVE_OPTIONS, false);\n    for (int i = 0; i < g_011dab50.',
                            '}  // namespace fnv_007d3aa0', '''    uiFlags &= ~FLAG_SAVE_OPTIONS;
    brightnessOption = nullptr;
    for (const auto& option : FnvOptions::Settings()) {
        if (option->pfChangeFn)
            option->pfChangeFn(option.get());
        if (option->pfChangeFn == &::SettingsMenu_Brightness)
            brightnessOption = option.get();
    }
    uiFlags |= FLAG_SAVE_OPTIONS;
}
''')
    source = source.replace('reinterpret_cast<::StartMenu::UserOption*&>(unk1b4)', 'brightnessOption')
    source = source.replace('reinterpret_cast<BGSSaveLoadFileEntry*&>(unk1b0)', 'selectedSave')
    source = source.replace('reinterpret_cast<BGSSaveLoadFileEntry*>(unk1b0)', 'selectedSave')
    source = source.replace('*(BGSSaveLoadFileEntry**)((char*)DAT_011daac0 + 0x1b0)', 'DAT_011daac0->selectedSave')
    source = source.replace('extern OptionArray g_011dab88;', '')
    source = source.replace('extern ArrT DAT_011dab50;\nextern ArrT DAT_011dab88;', '')
    source = source.replace('((OptionArray*)&g_011dab88)->FUN_00877a30(i)', 'FnvOptions::Choices()[i].get()')
    source = source.replace('g_011dab88.FUN_0044ddc0()', 'FnvOptions::Choices().size()')
    source = source.replace('DAT_011dab50.FUN_0044ddc0()', 'FnvOptions::Settings().size()')
    source = source.replace('DAT_011dab88.FUN_0044ddc0()', 'FnvOptions::Choices().size()')
    source = source.replace('*DAT_011dab50.FUN_00877a30(p)', 'FnvOptions::Settings()[p].get()')
    source = source.replace('*DAT_011dab88.FUN_00877a30(kIter)', 'FnvOptions::Choices()[kIter].get()')
    for address in ('007d0440', '007d0680'):
        name = CHOICES[address]
        source = source.replace('->pfChooseFn == ' + name.split('::')[-1], '->pfChooseFn == &' + name)
    return wire_confirmation(wire_menu_owner(wire_option_calls(port_option_callbacks(source))))


def wire_menu_owner(source):
    # 007cb7d0 stores the validated menu at 011daac0; 007cb5b0 clears it.
    # Every recovered namespace with this exact declaration uses that location.
    source = re.sub(r'(?m)^ *extern StartMenu\* DAT_011daac0;\n', '', source)
    source = source.replace('fnv_007cb5b0::DAT_011daac0', '::DAT_011daac0')
    source = source.replace('struct OptionMenuOperations : StartMenu', '''StartMenu* DAT_011daac0 = nullptr;
void __cdecl StartMenu_CreateMenuElements();
struct OptionMenuOperations : StartMenu''')
    source = source.replace('extern Menu* g_pStartMenu;', '')
    source = source.replace('g_pStartMenu = pMenu2;', '::DAT_011daac0 = static_cast<StartMenu*>(pMenu2);')
    source = source.replace('*static_cast<StartMenu*>(g_pStartMenu)', '*::DAT_011daac0')
    source = source.replace('if (g_kSMMenuQueue.HasPending())\n        SMUnk007cc6e0();',
                            'if (FnvOptions::Choices().empty())\n        ::StartMenu_CreateMenuElements();')
    return source


def wire_option_calls(source):
    # The PC methods were split between several recovered receiver names.
    source = source.replace('void OptionListPopulation::StartMenu_PopulateOptionsListBox(',
                            'void OptionMenuOperations::StartMenu_PopulateOptionsListBox(')
    source = replace_region(source, 'struct OptionListPopulation : StartMenu', '// @fnv 0x007d42b0')
    source = source.replace('((VObj*)((char*)DAT_011daac0 + 0xb4))',
                            'reinterpret_cast<VObj*>(&DAT_011daac0->m_kSecondOptionListBox)')
    source = source.replace('(reinterpret_cast<VObj*>(reinterpret_cast<char*>(DAT_011daac0) + 0xb4))',
                            'reinterpret_cast<VObj*>(&DAT_011daac0->m_kSecondOptionListBox)')
    source = source.replace('((Tile**)((char*)this + 0x28))[aeIndex]', 'm_pTiles[aeIndex]')
    source = source.replace('    if (m_pTiles[aeIndex])',
                            '    if (static_cast<unsigned>(aeIndex) < 23 && m_pTiles[aeIndex])')
    source = source.replace('    void ApplyUserOptions();\n', '')
    source = source.replace('void StartMenu_Wrap::ApplyUserOptions()', 'void ApplyUserOptions(StartMenu& menu)')
    start = source.index('void ApplyUserOptions(StartMenu& menu)')
    end = source.index('}  // namespace fnv_007d3aa0', start)
    body = source[start:end].replace('uiFlags', 'menu.uiFlags').replace('brightnessOption', 'menu.brightnessOption')
    body = body.replace('FLAG_SAVE_OPTIONS', 'StartMenu::FLAG_SAVE_OPTIONS')
    source = source[:start] + body + source[end:]
    source = source.replace('        ApplyUserOptions();', '        fnv_007d3aa0::ApplyUserOptions(*this);')
    source = replace_region(source, 'struct Context\n{', '    bool FUN_004a4080(unsigned int);\n    void StartMenu_SetFlag(unsigned int, bool);',
                            'struct Context : StartMenu\n{\n')
    source = source.replace('        list.Refresh();', '        m_kOptionHelper.RemoveAll();')
    source = source.replace('panel.ListBox_StartMenu_Option_', 'reinterpret_cast<PanelProxy&>(m_kFirstOptionListBox).ListBox_StartMenu_Option_')
    source = replace_region(source, 'namespace fnv_007cfd20 {', '// @fnv 0x007cfd20')
    source = source.replace('}  // namespace fnv_007cfd20', '')
    source = source.replace('__declspec(selectany) SM7d6* DAT_011daac0 = 0;', 'extern StartMenu* DAT_011daac0;')
    a = source.index('void StartMenu_ChooseSettings()\n{')
    b = source.index('\n}', a)
    source = source[:a] + source[a:b].replace('DAT_011daac0->FadeTile(', 'static_cast<OptionMenuOperations*>(DAT_011daac0)->FadeTile(') + source[b:]
    source = source.replace('GetTileValueID(_kListBoxNumFiltered', 'fnv_007d6ff0::GetTileValueID(_kListBoxNumFiltered')
    source = source.replace('void FUN_007cfd20_shell::StartMenu_UpdateCanLoadStatus()', 'void StartMenu::StartMenu_UpdateCanLoadStatus()')
    source = source.replace('    void StartMenu_UpdateCanLoadStatus();\n', '')
    source = source.replace('((BackMenuActions*)DAT_011daac0)->StartMenu_UpdateCanLoadStatus();',
                            'DAT_011daac0->StartMenu_UpdateCanLoadStatus();')
    source = source.replace('struct StartMenuInit : StartMenu\n{\n    void StartMenu__Create(bool abInGame, bool abForceReload);\n    void FUN_00a1dc20(int);\n};', '')
    source = source.replace('struct OptionMenuOperations : StartMenu', '''int __cdecl GetTileValueID(const char*, int);
void StartMenu::OptionListBox::SetEnabled(bool on)
{
    static const int trait = GetTileValueID("_enabled", -1);
    if (m_pListTile)
        m_pListTile->Set(trait, static_cast<int>(on));
}

namespace fnv_007cbaf0 { void Init(StartMenu&, bool, bool); }
struct OptionMenuOperations : StartMenu''')
    source = source.replace('static_cast<OptionMenuOperations*>(g_pStartMenu)->Init(abInGame, abForceReload);',
                            'fnv_007cbaf0::Init(*static_cast<StartMenu*>(g_pStartMenu), abInGame, abForceReload);')
    start = source.index('void StartMenuInit::StartMenu__Create(')
    end = source.index('}  // namespace fnv_007cbaf0', start)
    body = source[start:end].replace('StartMenuInit::StartMenu__Create(', 'Init(StartMenu& self, ')
    body = re.sub(r'\b(m_k\w+|m_pTiles|pMenu|unk1b8|saveTile|loadTile|continueTile|optionTrait)\b', r'self.\1', body)
    body = body.replace('FLAG_INGAME', 'StartMenu::FLAG_INGAME').replace('FUN_00a1dc20(0);', 'self.Menu::FUN_00a1dc20(false);')
    body = body.replace('IsFlagSet(FLAG_FORCE_RELOAD)', 'self.IsFlagSet(StartMenu::FLAG_FORCE_RELOAD)')
    body = body.replace('((MenuOpsLocal*)this)', 'reinterpret_cast<MenuOpsLocal*>(&self)').replace('ApplyUserOptions(*this)', 'ApplyUserOptions(self)')
    source = source[:start] + body + source[end:]
    target = r'((?:DAT_011daac0->)?m_k(?:(?:First|Second|Third)OptionListBox|DownloadOptions))'
    source = re.sub(r'(?:reinterpret_cast<\w+[\*&]>|\(\(\w+\*\))\(?&?' + target +
                    r'\)(?:\.|->)ListBox_StartMenu_Option_SetEnabled\(', r'\1.SetEnabled(', source)
    return source
