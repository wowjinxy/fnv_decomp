"""Use the Windows SDK controls owner instead of separate matching shadows."""

import re

from x64_startup_tasks import replace_region
from x64_startup_options import STAGING, port_labels, port_menu_creation, port_option_storage


def port_input_menu(source):
    source = re.sub(r'(?m)^extern [^\n]*GlobalObject_00709f00 g_(?:011d8c4c|011e0850);[^\n]*\n', '', source)
    source = source.replace('void GetIsControllerDisabled()\n{\n    g_011d8c4c.GetBoolValue();',
                            'bool GetIsControllerDisabled()\n{\n    return FnvInput::ControllerDisabled();')
    source = source.replace('reinterpret_cast<bool(__cdecl*)()>(GetIsControllerDisabled)()', 'FnvInput::ControllerDisabled()')
    source = source.replace('InterfaceManager_GetSingleton()->InterfaceManager_SetXBOXController(!bOn);',
                            'FnvInput::SetControllerOption(!bOn);')
    source = source.replace('Controls_EnableRumble(g_011e0850.Setting_SetValueB(apUOpt->field_14 == 1)->GetBoolValue());',
                            'FnvInput::SetRumblePreference(apUOpt->field_14 == 1);')
    source = source.replace('g_011e0850.GetBoolValue()', 'FnvInput::RumblePreference()')
    for begin, end in (
        ('struct HWND__;\nextern "C" __declspec(dllimport) HWND__* __stdcall GetActiveWindow();',
         'struct FUN_007cf5c0_Class'),
        ('struct Input151\n{', 'struct Settings151\n{'),
        ('static InputDevice_7d* GetInputDevice_7d()', 'static void ShowInvalidBindingMessage_7d()'),
    ):
        start = source.index(begin)
        source = source[:start] + source[source.index(end, start):]
    source = source.replace('extern char* DAT_011f35cc;', '')
    source = source.replace('    if (DAT_011f35cc)\n    {\n        DAT_011f35cc[0x1b88] = acValue;\n    }',
                            '    FnvInput::EnableRumble(acValue != 0);')
    source = source.replace('        Controls_EnableRumble(', '        FnvInput::EnableRumble(')
    source = source.replace('reinterpret_cast<Hot*>(g_osGlobals->Main_GetControls())->UpdateState_005407b0(',
                            'FnvInput::DisableController(')
    source = source.replace('        g_osGlobals->Main_GetControls();\n', '')
    source = source.replace('reinterpret_cast<HotkeyWheelDisplay*>(g_osGlobals->Main_GetControls())->DispatchByType(',
                            'FnvInput::DeviceCount(')
    source = source.replace('reinterpret_cast<InputManagerStandIn*>(g_osGlobals->Main_GetControls())->Controls_SaveControls();',
                            'FnvInput::Save();')
    source = source.replace('reinterpret_cast<Input151* (__thiscall*)(OSGlobals*, int, int, unsigned char)>'
                            '(GetInputForKeyBinding)(g_osGlobals, action, 3, (unsigned char)key)->BindInputKey()',
                            'FnvInput::Bind(action, 3, static_cast<unsigned char>(key))')
    # Explicitly name each operation. Do not expose the native object through
    # the x86 menu's byte-offset view, even temporarily.
    receiver = r'\(reinterpret_cast<InputDevice_7d\*>\(g_osGlobals->Main_GetControls\(\)\)\)\s*->'
    source = re.sub(receiver, 'FnvInput::', source)
    source = source.replace('((BindingInput*)g_osGlobals->Main_GetControls())->', 'FnvInput::')
    for name in ('g_pkSMOSGlobals', 'g_osGlobals'):
        source = source.replace(name + '->Main_GetControls()->Controls_GetMouseButton(', 'FnvInput::Mouse(')
    for old, new in (
        ('Controls_GetKeyboardButton', 'Key'), ('Controls_GetMouseButton', 'Mouse'),
        ('Controls_GetUserAction', 'Action'), ('BindInputKey', 'Bind'), ('GetByteAt', 'Binding'),
        ('GetField1B08', 'MouseButtonCount'), ('Controls_GetButtonCount', 'JoystickButtonCount'),
        ('Controls_GetHatCount', 'JoystickHatCount'), ('Controls_GetJoystickHat', 'JoystickHat'),
        ('Controls_GetJoyStickButton', 'JoystickButton'),
    ):
        source = source.replace('FnvInput::' + old + '(', 'FnvInput::' + new + '(')
    source = source.replace('FnvInput::GetAxisState(0, ', 'FnvInput::ControllerAxis(')
    source = re.sub(r'FnvInput::Controls_SetActionMapping\(action, ([12]), 0xff\);',
                    r'FnvInput::Unbind(action, \1);', source)
    return '#include "fnv_native_controls.h"\n' + source


def port_user_options(source):
    # The matching TU recovered three different padded PC views of UserOption.
    # Callback identity is significant, so do not introduce wrapper callbacks.
    for shadow, end, variable, value, default in (
        ('P13a0', 'extern PC13a0* g_thePlayer;', 'pState', 'a', 'b'),
        ('Struct_007d30e0', '// @fnv 0x007d30e0', 'apUOpt', 'field_14', 'field_18'),
        ('SaveOpt', '// @fnv 0x007d2fc0', 'pSaveOpt', 'state', 'mode'),
    ):
        source = replace_region(source, 'struct ' + shadow + '\n{', end)
        source = source.replace(f'{shadow}* {variable}', 'StartMenu::UserOption* ' + variable)
        source = source.replace(variable + '->' + value, variable + '->iVal')
        source = source.replace(variable + '->' + default, variable + '->iDefaultVal')
    source = source.replace('*(int*)((char*)DAT_011daac0 + 0x1bc)', 'DAT_011daac0->saveTile')
    for address, field in (('1bc', 'saveTile'), ('1c0', 'loadTile'), ('1c4', 'continueTile')):
        source = source.replace(f'reinterpret_cast<Tile*&>(unk{address})', field)
        source = source.replace(f'(*(Tile**)((char*)this + 0x{address}))->Set(*(int*)((char*)this + 0x1d0), 1);',
                                f'if ({field}) {field}->Set(optionTrait, 1);')
    source = source.replace('*reinterpret_cast<Tile**>(reinterpret_cast<char*>(DAT_011daac0) + 0x1cc)',
                            'DAT_011daac0->rumbleTile')
    source = source.replace('*reinterpret_cast<int*>(reinterpret_cast<char*>(DAT_011daac0) + 0x1d0)',
                            'DAT_011daac0->optionTrait')
    source = source.replace('reinterpret_cast<unsigned int&>(unk1d0)', 'optionTrait')
    source = source.replace('reinterpret_cast<int&>(unk1d0)', 'optionTrait')
    source = source.replace('(int)unk1d0', 'optionTrait')
    source = source.replace('*reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1c8)', 'unk1c8')
    source = source.replace('struct FUN_007d6160_shell\n{', 'struct FUN_007d6160_shell : StartMenu\n{')
    source = source.replace('AdvanceCounter((int*)((char*)this + 0x1c8));', 'AdvanceCounter(&unk1c8);')
    source = replace_region(source, '            reinterpret_cast<WheelAction*>(\n',
                            '            DAT_011daac0->SetFlag(StartMenu::FLAG_OPTIONS_DIRTY, true);',
                            '            FnvInput::ResetBindings(DAT_011daac0->unk1c8);\n')
    source = replace_region(source, 'struct ConfigEntry\n{', 'struct MenuSetting\n{', '''
static void DisplayOption(StartMenu& menu, StartMenu::UserOption* option, Tile* tile);
extern StartMenu* DAT_011daac0;

// 007cfdc0 uses a checked cast: this list includes ordinary options.
static void ApplyConfigEntry(Tile* tile, StartMenu::Option* data)
{
    if (!DAT_011daac0)
        return;
    FnvOptions::RestoreDefault<StartMenu::UserOption>(data,
        [tile](auto* entry) { DisplayOption(*DAT_011daac0, entry, tile); },
        [] { if (DAT_011daac0) DAT_011daac0->uiFlags |= StartMenu::FLAG_OPTIONS_DIRTY; });
}

''')
    source = source.replace('void __cdecl ApplyConfigEntry();', '')
    source = source.replace('reinterpret_cast<LBOpt&>(m_kDownloadOptions).ListBox_ItemChange_Traverse(ApplyConfigEntry, 0, 0x7fffffff);',
                            'FnvOptions::ForEach(m_kDownloadOptions, ApplyConfigEntry);')
    source = re.sub(r'(?m)^    void StartMenu_DisplayOption\(.*?;\n', '', source)
    source = source.replace('StartMenu_DisplayOption(m_pUserOption, 0);', 'DisplayOption(*this, m_pUserOption, nullptr);')
    source = replace_region(source, 'struct StartMenuOptionTile\n{', '// Refreshes a user option')
    source = source.replace('void StartMenuOptionUpdater::StartMenu_DisplayOption(StartMenu::UserOption* apOption, void* apTile)',
                            'static void DisplayOption(StartMenu& menu, StartMenu::UserOption* apOption, Tile* apTile)')
    source = source.replace('apTile = m_kDownloadOptions.GetTileForData(apOption);',
                            'apTile = FnvOptions::FindTile(menu.m_kDownloadOptions, apOption);')
    source = source.replace('((StartMenuOptionTile*)apTile)->Set(', 'apTile->Set(')
    source = source.replace('apOption->iVal <= apOption->iNumSettings - 1',
                            'static_cast<unsigned>(apOption->iVal) < apOption->iNumSettings')
    return port_option_list(source)


def port_option_list(source):
    # Select the real 007d6ff0 body for all three list boxes. Its base includes
    # the list head; adding a byte offset to the vtable is not portable.
    source = replace_region(source, 'struct DebrisData;\nstruct AEList\n{', 'struct FUN_007254d0_t\n{')
    source = replace_region(source, 'struct FUN_007a62e0\n{', 'struct FUN_00a1ddb0_shell\n{')
    source = replace_region(source, 'struct FUN_007d6ff0_shell\n{', '// @fnv 0x007d6ff0', '''
struct FUN_007d6ff0_shell {
    void ListBox_StartMenu_Option_SetTotalListHeight();
};
} // namespace fnv_007d6ff0

#include "fnv_native_option_list.h"
#include "fnv_native_tile_lookup.h"
using NativeMenuItem = ListBoxItem<StartMenu::Option*>;
using NativeMenuNode = BSSimpleList<NativeMenuItem*>;
template<> BSSimpleList<NativeMenuItem*>::BSSimpleList() : m_item(nullptr), m_pkNext(nullptr) {}
template<> BSSimpleList<NativeMenuItem*>::~BSSimpleList();
template<> void NativeMenuNode::RemoveAll()
{
    m_item = nullptr;
    while (auto* next = m_pkNext) {
        m_pkNext = next->m_pkNext;
        next->m_pkNext = nullptr;
        delete next;
    }
}
template<> BSSimpleList<NativeMenuItem*>::~BSSimpleList() { RemoveAll(); }

''')
    source = replace_region(source, 'void* FUN_007d6ff0_shell::CreateListItem(', '    if (pParent &&', '''
template<> Tile* ListBox<StartMenu::Option*>::AddItem(StartMenu::Option* aAssociatedData,
    const char* apcItemString, int(__cdecl* apCompareFn)(NativeMenuItem*, NativeMenuItem*),
    const char* apcTemplateName)
{
    using namespace fnv_007d6ff0;
    auto* pParent = m_pListTile;
    auto* pcTemplate = pTemplateName;
    Tile* pTile;
''')
    start = source.index('template<> Tile* ListBox<StartMenu::Option*>::AddItem(')
    end = source.index('}  // namespace fnv_007d6ff0', start)
    body = source[start:end].replace('if (!pTile->GetValue(0xfaa))', 'if (!pTile) return nullptr;\n        if (!pTile->GetValue(0xfaa))')
    body = replace_region(body, '        if (apCompareFn)', '            ((TGF*)pParent)', '''
        auto* item = new NativeMenuItem{pTile, aAssociatedData, false};
        auto& list = static_cast<NativeMenuNode&>(*this);
        FnvOptions::Insert(list, item, apCompareFn);
        if (apCompareFn) {
            if (usFlags & 1)
                ((fnv_007d6ff0::FUN_007d74c0_class*)this)->ListBox_StartMenu_Option_Synchronize();
        } else {
            if (usFlags & 1) {
                ((FUN_007254d0_t*)this)->AccumulateTileHeight(pTile);
                ((FUN_007d6ff0_shell*)this)->ListBox_StartMenu_Option_SetTotalListHeight();
            }
            pTile->Set(0xfac, static_cast<int>(m_usSelectedIndex++));
        }
        if (!list.m_pkNext &&
''')
    source = source[:start] + body + source[end + len('}  // namespace fnv_007d6ff0'):]
    source = replace_region(source, 'struct OptSI\n{', 'struct TV30\n{', '''
using OptSI = StartMenu::UserOption;
''')
    source = source.replace('->FUN_007cc5d0(', '->IsForModes(')
    source = re.sub(r'\(\(OptionListAccess\*\)&(m_k(?:First|Second)OptionListBox)\)\s*->CreateListItem\(',
                    r'\1.AddItem(', source)
    source = replace_region(source, 'struct Scratch\n{', 'extern ArrT DAT_011dab50;')
    source = source.replace('int __stdcall XInputGetState_009f996e(int a, Scratch* s);', '')
    source = source.replace('void __cdecl UpdateSaveOption();\nvoid __cdecl SettingsMenu_ToggleHardcore();', '')
    source = source.replace('struct LbT : ListBox<OptSI*>', 'struct LbT : StartMenu::OptionListBox')
    source = source.replace('    Tile* CreateListItem(OptSI* o, int a, int b, int c);\n', '')
    start = source.index('void OptionListPopulation::StartMenu_PopulateOptionsListBox')
    end = source.index('namespace fnv_007d52a0 {', start)
    body = source[start:end]
    for decl in ('        ListObj* val;', '        Scratch v30;', '        void* flag;', '        bool node;'):
        body = body.replace(decl + '\n', '')
    body = body.replace('reinterpret_cast<LbT&>(m_kDownloadOptions).RemoveAll();',
                        'rumbleTile = nullptr;\n            m_kDownloadOptions.RemoveAll();')
    body = replace_region(body, '                if ((*DAT_011dab50.', '                    pM = reinterpret_cast<TV38*>', '''
                auto* option = *DAT_011dab50.FUN_00877a30(p);
                if (!option || !option->IsForModes(aiModes))
                    continue;
                const auto change = option->pfChangeFn;
                const bool rumble = change == &StartMenu_SetRumble;
                if ((rumble || change == &fnv_007d2fc0::UpdateSaveOption) &&
                    !FnvInput::RefreshControllerConnection())
                    continue;
                res = m_kDownloadOptions.AddItem(option, option->pDisplayText, nullptr, option->pTemplate);
                if (!res)
                    continue;
                if (rumble) {
                    rumbleTile = res;
                    res->Set(optionTrait, static_cast<int>(FnvInput::ControllerAvailable()));
                }
                if (change == &fnv_007d13a0::SettingsMenu_ToggleHardcore) {
                    const int enable = !StartMenu_MainMenuIsActive() && DAT_011dea3c &&
                                       !DAT_011dea3c->FUN_005a03f0(4);
                    res->Set(0xfaf, enable);
                    res->Set(optionTrait, enable);
                    for (auto* child = res->xChildren.m_pkHead; child; child = child->next)
                        if (child->tile) {
                            child->tile->Set(optionTrait, enable);
                            child->tile->Set(0xfaf, enable);
                        }
                }
                if (option->eType == 2 && option->iNumSettings)
                    res->SetUInt(0x1007, option->iNumSettings - 1);
                if (option->iArrowSpacing)
                    res->SetUInt(0x1008, option->iArrowSpacing);
                DisplayOption(*this, option, res);
            }

            for (kIter = 0; kIter < DAT_011dab88.FUN_0044ddc0(); ++kIter)
            {
                auto* option = *DAT_011dab88.FUN_00877a30(kIter);
                if (option && option->IsForModes(aiModes))
                {
                    j = m_kDownloadOptions.AddItem(option, option->pDisplayText, nullptr, "lb_meter_template");
                    if (!j)
                        continue;
                    j->SetName(option->pDisplayText);
                    j->Set(0x1007, 0x10);
''')
    return source[:start] + body + source[end:]


def port_controller_ui(source):
    # Keep the UI's independent connection snapshot. Reading XInput here
    # must not move gameplay's previous/current packet window.
    source = source.replace('extern XS DAT_011d8a54;\nextern XS DAT_011d8a6c;\n', '')
    source = source.replace('extern bool DAT_011d8a84;\n', '')
    source = source.replace('using ::DAT_011d8a84;\n', '')
    source = source.replace('    DAT_011d8a54 = DAT_011d8a6c;\n    DAT_011d8a84 = !XInputGetState_009f996e(0, &DAT_011d8a6c);',
                            '    const bool DAT_011d8a84 = FnvInput::RefreshControllerConnection();')
    source = source.replace('    Scratch buf;\n    DAT_011d8a84 = XInputGetState_009f996e(0, &buf) == 0;',
                            '    FnvInput::RefreshControllerConnection();')
    source = source.replace('((IMX*)this)->UpdateControllerState(DAT_011d8a84);',
                            'SwitchControllerModes(DAT_011d8a84);')
    start = source.index('struct GlobalObject_011d8c4c\n{')
    end = source.index('struct FUN_007e6700_Helper', start)
    source = source[:start] + '''
// 00719740. The boolean argument belongs to SwitchControllerModes, not
// to the no-argument singleton getter at 004b7210.
void FnvInput::SetControllerOption(bool disabled)
{
    if (auto* manager = ::InterfaceManager_GetSingleton())
        manager->Disable360Controller(disabled);
}
void InterfaceManager::Disable360Controller(bool disabled)
{
    FnvInput::DisableController(disabled);
    SwitchControllerModes(!disabled);
}
bool InterfaceManager::Get360ControllerDisabled() { return FnvInput::ControllerDisabled(); }
bool InterfaceManager::InterfaceManager_Has360Controller() { return FnvInput::ControllerAvailable(); }
bool InterfaceManager::Has360Controller() { return FnvInput::ControllerAvailable(); }

''' + source[end:]
    start = source.index('struct TileList\n{', source.index('void UpdateStartMenuTile();'))
    end = source.index('struct AnimationItem\n{', start)
    source = source[:start] + '''
// 00719630. Menu root and global traits are pointers, not fields at
// fixed offsets 0x9c and 0xa0 on both targets.
void InterfaceManager::SwitchControllerModes(bool)
{
    const bool available = FnvInput::ControllerAvailable();
    ::Tile_AddToTable("&xenon;", available);
    ::Tile_AddToTable("&xbox;", available);
    if (pGlobalsTile)
        pGlobalsTile->Set(::Tile_TextToTrait("_Has360Controller"), available);
    if (pMenuRoot) {
        ::RecursivelySetVisibilityDirty(pMenuRoot);
        auto* node = pMenuRoot->xChildren.m_pkHead;
        while (node) {
            auto* tile = node->tile;
            node = node->next;
            if (tile && tile->Tile_GetMenu())
                tile->Tile_GetMenu()->HandleControllerConnectOrDisconnect(available);
        }
    }
    ::UpdateStartMenuTile();
}

''' + source[end:]
    return '#include "fnv_native_controls.h"\n' + source


def port_controls(source, path):
    if path == STAGING:
        return port_menu_creation(source)
    source = port_labels(source, path)
    if path == 'include/StartMenu.h':
        # 007cfd20, 007d2fc0 and 007d42b0 use these as pointers. The intervening
        # device number and final trait ID stay 32-bit even in the Win64 build.
        source = source.replace('    int unk1b0;', '    BGSSaveLoadFileEntry* selectedSave;')
        source = source.replace('    int unk1b4;', '    UserOption* brightnessOption;')
        source = source.replace('    StartMenu();', '''    StartMenu();
    void StartMenu_UpdateCanLoadStatus();
    void ShowConfirmation(int modes, unsigned char flags);
    void ShowConfirmation(int modes, int x, int y, unsigned char flags);
    void ShowConfirmation(int modes, int x, int y, int width, bool warning);
    void FadeOptionTile(int index, bool show, int trait, float duration);''')
        source = source.replace('        virtual Tile* GetTileForButton(int aeButton);',
                                '        virtual Tile* GetTileForButton(int aeButton);\n        void SetEnabled(bool on);')
        source = source.replace('        const char* pTemplate;', '''        ~UserOption() override;
        const char* pTemplate;''')
        source = source.replace('        const char** pValueStrings;', '        const char** pValueStrings = nullptr;')
        return replace_region(source, '    int unk1bc;', '    StartMenu();', '''    Tile* saveTile;
    Tile* loadTile;
    Tile* continueTile;
    int unk1c8;
    Tile* rumbleTile;
    int optionTrait;

''')
    if path == 'src/fallout/interface/interfacemanager.cpp':
        return port_controller_ui(source)
    if path == 'src/fallout_shared/globalfunc.cpp':
        source = source.replace('extern bool DAT_011d8a84;\nextern MobileObject g_011d8c4c;\n', '')
        return '#include "fnv_native_controls.h"\n' + source.replace(
            'return DAT_011d8a84 && (InterfaceManager_GetSingleton(), g_011d8c4c.GetCharControllerFlag());',
            'return FnvInput::ControllerAvailable();')
    if path == 'src/fallout/interface/menus/startmenu.cpp':
        return port_option_storage(port_user_options(port_input_menu(source)))
    if path == 'src/fallout/interface/hotkeyswheel.cpp':
        start = source.index('int InputManager::Controls_GetUserAction(')
        body = source.index('\n{', start)
        end = source.index('\n}', body)
        return ('#include "fnv_native_controls.h"\n' + source[:body] +
                '\n{\n    return FnvInput::Action(eAction, toggleFlags);' + source[end:])
    if path == 'src/bsmenu/xuserinterface.cpp':
        # Both dialog branches can yield exclusive mouse input from a
        # worker thread. Never hold the device lock across MessageBox.
        source = re.sub(r'// pdb: class Controls,.*\nstruct Controls\s*\{[^{}]*\};\n', '', source)
        source = source.replace('extern OSGlobals* DAT_011dea0c;', '')
        source = source.replace('int result = 6;', 'int result = 6;\n    auto* main = FnvStartup::MainInstance();')
        source = source.replace('DAT_011dea0c->GetInputControls()->Controls_IsMouseInBackground()',
                                'FnvInput::MouseNonExclusive()')
        source = source.replace('DAT_011dea0c->GetInputControls()->RecreateDevice(1);',
                                'FnvInput::RecreateMouse(true);')
        source = source.replace('DAT_011dea0c->GetInputControls()', 'FnvInput::Instance()')
        source = source.replace('DAT_011dea0c->GetThreadId()', 'FnvStartup::MainThread(main)')
        return '#include "fnv_native_controls.h"\n#include "fnv_startup_state.h"\n' + source.replace(
            'DAT_011dea0c &&', 'main &&')
    if path == 'src/generated/setting_eh_initializers.cpp':
        # The controls options live in the native settings catalog.
        return re.sub(r'(?m)^Setting_\w+ g_011f35(?:d0|dc|e8)\([^;\n]*;\n', '', source)
    if path == 'src/fallout/interface/forenderedmenu.cpp':
        source = source.replace('extern char* DAT_011f35cc;', '')
        return '#include "fnv_native_controls.h"\n' + source.replace(
            '    return DAT_011f35cc;', '    return reinterpret_cast<char*>(FnvInput::Instance());')
    if path == 'src/staging/blk_007a0000_od.cpp':
        # The caller in interface.cpp uses C linkage and expects a pointer.
        source = source.replace('extern int DAT_011dea14;', '')
        return '#include "fnv_startup_world.h"\n' + source.replace(
            'int __cdecl Main_LandLODNode()\n{\n    return DAT_011dea14;',
            'extern "C" void* __cdecl Main_LandLODNode()\n{\n    return FnvStartup::LandLodRoot();')
    if path == 'src/fallout/misc/main.cpp':
        source = '#include "fnv_native_controls.h"\n' + source
        source = source.replace('''    if (Controls_GetInstance())
    {
        Controls_ClearKeystrokes(Controls_GetInstance());
        PollHotkeys_00a23010(Controls_GetInstance());
        Controls_ClearUserActions(Controls_GetInstance());
    }''', '    FnvInput::ResetOnActivation();')
        source = source.replace('PollHotkeys_00a23010(Controls_GetInstance());', 'FnvInput::Poll();')
        source = source.replace('ClearHotkeys_00a253d0(Controls_GetInstance());', 'FnvInput::ClearActions();')
        source = source.replace('Controls_GetInstance()->Controls_IsMouseInBackground()', 'FnvInput::MouseNonExclusive()')
        source = source.replace('Controls_GetInstance(0x1e, 1)->Controls_GetUserAction()', 'FnvInput::Action(0x1e, 1)')
        source = source.replace('Controls_GetInstance(0x9d, 0)->Controls_GetKeyboardButton()', 'FnvInput::Key(0x9d, 0)')
        source = source.replace('    TESMain_OnIdle_PollControls();',
                                '    static_cast<fnv_0086f390::FUN_0086f390_shell*>(static_cast<void*>(this))'
                                '->TESMain_OnIdle_PollControls();')
        regions = (
            ('struct FUN_00a236f0_data', 'class A237F0Object'),
            ('namespace fnv_00a24830 {', 'namespace fnv_0086f940 {'),
        )
    elif path == 'src/staging/blk_00a20000_od_ob1_variant.cpp':
        regions = (('// Reconstruction of FUN_00a22660', 'struct S_00a25920_Obj'),)
    elif path == 'src/staging/blk_00a20000_od.cpp':
        regions = (
            ('struct FUN_00a24f10_Class', 'struct InputManager\n{'),
            ('struct FUN_00a26310_Class', 'struct FUN_00a22640_Class'),
            ('struct FUN_00a24b70_Class', 'struct FUN_00a25d70_Class'),
            ('struct FUN_00a262d0_Class', 'extern unsigned char DAT_011f35ae;'),
            ('struct InputDevice\n{', '// FUN_00a232c0'),
            ('class SpawnedObject\n{', 'void __cdecl FUN_00ec61c0('),
            ('void DIEnumDevicesCallback();', 'struct FUN_00a25810_Target'),
            ('extern int DAT_01100ee4;', '// @fnv 0x00a25bb0'),
            ('namespace fnv_00a22e10 {', 'extern unsigned char DAT_011f35ae;'),
        )
    else:
        return source
    for begin, end in regions:
        start = source.index(begin)
        source = source[:start] + source[source.index(end, start):]
    return source
