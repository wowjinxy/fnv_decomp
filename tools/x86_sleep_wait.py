"""Win32 sleep/wait and quantity menus: distinct owners for the shared six-tile layout."""
from x86_doors import block, edit

UI = 'src/fallout/interface/'
MENUS = UI + 'menus/'


def sleep_wait(text, path):
    if path == 'include/PlayerCharacter.h':
        text = edit(text, '    unsigned int layoutPadding650[8];', '''    unsigned int layoutPadding650;
    int sleepWaitHours;                                  // 005C1A00, 0094DF60
    bool sleeping;
    unsigned char padding659[0x17];''')
        text = block(text, '    bool m_bHasPerks;', '    union\n', '''    int hardcoreMode;                                    // 004D1360 tests a DWORD
''')
        text = edit(text, 'unsigned char unkE1C[0x34];', '''unsigned char unkE1C[0x1D];
            bool resetHardcoreTimer;
            unsigned char paddingE3A[0x16];''')
        return edit(text, '    bool IsSleepingOrResting();', '''    bool IsSleepingOrResting();
    void PlayerSleep();
    void UpdateHardcoreMode();''')
    if path == 'include/Actor.h':
        return edit(text, '    void RestoreHealth(float);',
                    '    void RestoreHealth(float);\n    void RestoreFullHealthAndConditions();')
    if path == 'src/fallout/ai/actor.cpp':
        text = block(text, 'struct ActorAVResetShell : public Actor', '// @fnv 0x008a0960', '')
        start = text.index('void ActorAVResetShell::Actor_RestoreFullHealthAndConditions()')
        end = text.index('\n}', start)
        part = text[start:end].replace('ActorAVResetShell::Actor_', 'Actor::')
        part = edit(part, '_gModifierZero', '0.0', 2)
        part = edit(part, 'DAT_01013974', '1000.0f', 7)
        return text[:start] + part + text[end:]
    if path == 'src/fallout/ai/playercharacter.cpp':
        text = block(text, 'namespace fnv_0094df80 {', 'namespace fnv_0094e1d0 {',
                     '#include "fnv_win32_sleep.inl"\n\n')
        text = block(text, 'class TimeGlobal\n{\n  public:\n    float FUN_0084d030();',
                     'extern unsigned char DAT_011e07a8;', '')
        text = edit(text, 'g_timeGlobal.FUN_0084d030() * ::DAT_011f2250',
                    '::g_timeGlobal.fDelta * ::DAT_011f2250')
        # 946C3E/946CA7 push false for AD8830, not AD7550 (ret 12
        # including the return buffer). The name getter remains external.
        text = block(text, 'struct InputSound\n', 'struct InputSetting\n', '')
        text = edit(text, 'extern const char DAT_0108a8e0[], DAT_0108b064[], DAT_0108b050[];',
                    'extern const char DAT_0108a8e0[];')
        for addr, direction in [('064', 'Up'), ('050', 'Down')]:
            text = edit(text, 'BSAudio_QInstance()->BSAudio_GetSoundHandleByEditorName('
                        f'DAT_0108b{addr}, 0x40102, 0).FUN_00ad8830();',
                        f'::BSAudio_QInstance()->GetSoundHandleByEditorID("NPCHumanCrouch{direction}", 0x40102).Play(false);')
        return block(text, 'namespace fnv_00969c30 {', 'struct FUN_00969e70_Class', '')
    if path == 'include/Tile.h':
        return edit(text, '    bool IsTraitNonZero(int trait);', '''    bool IsTraitNonZero(int trait);
    bool IsTrue(int trait);
    void Poke(int trait, float value);''')
    if path == 'src/bsmenu/tile.cpp':
        # Do not infer the meaning of every IsTraitNonZero or SetTraitFloat
        # alias. Only redirect callers verified against these two routines.
        text = block(text, 'struct FUN_00a01230_shell : public Tile', '// Looks up the Value for aeTrait', '')
        text = block(text, 'struct FUN_00a01290_shell : public Tile', '// Sets the given trait to afValue', '')
        text = edit(text, 'FUN_00a01230_shell::IsTraitNonZero(', 'Tile::IsTrue(')
        text = edit(text, 'FUN_00a01290_shell::SetTraitAndReset(', 'Tile::Poke(')
        return edit(text, '((FUN_00a01230_shell*)pitem)->IsTraitNonZero(', 'pitem->IsTrue(')
    if path == 'include/QuantityMenu.h':
        text = block(text, '    unsigned char pTiles[0x1c];', '    QuantityMenu();', '''    Tile* m_pTiles[6];
    float lastValue;
    void AssignTileByID(int, Tile*) override;
    void HandleSelection(int, Tile*) override;
    void UpdateDialog() override;
    int GetClass() override;
    bool HandleMenuInput(int, float) override;
''')
        text = edit(text, '    int GetMenuID_00720a30();\n', '')
        return edit(text, '    void ClearGlobalAndDestroyMenu();\n', '')
    if path == 'include/SleepWaitMenu.h':
        text = edit(text, '    int GetClass_007bfbc0();\n', '')
        text = block(text, '    void DoClick_007c0220(', '    bool UpdateSleep();', '')
        return edit(text, '    bool QuantityMenu_IsWellFormedMenu();\n', '')
    if path == UI + 'menumanager.cpp':
        text = edit(text, 'int QuantityMenu::GetMenuID_00720a30()', 'int QuantityMenu::GetClass()')
        text = edit(text, '    ClearGlobalAndDestroyMenu();', '    this->QuantityMenu::~QuantityMenu();')
        return block(text, 'namespace fnv_00720a70 {', 'namespace fnv_00720e00 {', '''extern QuantityMenu* DAT_011da618;
// @fnv 0x00720a70
QuantityMenu::~QuantityMenu()
{
    DAT_011da618 = nullptr;
}

''')
    if path == MENUS + 'hudmainmenu.cpp':
        # 00772E90: HUD tile 32, trait 4003, same A01230 read.
        text = block(text, 'struct FUN_00a01230_shell : Tile', 'struct FUN_00a07530_shell : Tile', '')
        return edit(text, '((FUN_00a01230_shell*)HUDMainMenu_pme->pTiles[32])->IsTraitNonZero(4003)',
                    'HUDMainMenu_pme->pTiles[32]->IsTrue(4003)')
    if path == MENUS + 'quantitymenu.cpp':
        return quantity(text)
    if path == MENUS + 'sleepwaitmenu.cpp':
        return sleep(text)
    if path == UI + 'interface.cpp':
        text = edit(text, 'bool __fastcall IsSleepWaitMenuActive(SleepWaitMenu*);\n', '')
        return block(text, 'namespace fnv_007056f0 {', 'class FUN_004b7210_class;', '''// @fnv 0x007056f0
bool SleepWaitMenu_UpdateSleeping()
{
    Tile* root = ::Tile_GetMenuByClass(::ret_1012());
    auto* menu = root ? static_cast<SleepWaitMenu*>(root->GetMenu()) : nullptr;
    return ::InterfaceManager_GetSingleton() && ::InterfaceManager_GetSingleton()->bStateFlag0 &&
           menu && menu->UpdateSleep();
}

''')
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'bool __cdecl SleepWaitMenu_UpdateSleeping();\n', '')
        return 'bool __cdecl SleepWaitMenu_UpdateSleeping();\n' + edit(
            text, '== 0x3f4 && SleepWaitMenu_UpdateSleeping()', '== 0x3f4 && ::SleepWaitMenu_UpdateSleeping()')
    return text


def quantity(s):
    s = block(s, '// Stores tile into the tile array', '// If DAT_011da618 is set', '''#include "fnv_win32_menu_six.h"
#include "fnv_win32_menu_registry.h"
static_assert(sizeof(QuantityMenu) == 0x44 && offsetof(QuantityMenu, m_pTiles) == 0x28);
static_assert(offsetof(QuantityMenu, lastValue) == 0x40);

// @fnv 0x007a8ab0
void SleepWaitMenu::AssignTileByID(int index, Tile* tile)
{
    FnvMenuSix::Assign(m_pTiles, index, tile);
}

void QuantityMenu::AssignTileByID(int index, Tile* tile)
{
    FnvMenuSix::Assign(m_pTiles, index, tile);
}

QuantityMenu* DAT_011da618 = nullptr;
static void (__cdecl* quantityCallback)(int); // 011DA614

namespace fnv_007abdf0 {
int __cdecl Interface_GetCurrentRenderedMenu();
''')
    s = edit(s, 'DAT_011da618->FUN_00a1d910();', 'DAT_011da618->LoadMenuData();')
    s = block(s, 'struct MenuValueWatcher\n', '// @fnv 0x007ac170', '')
    s = edit(s, 'MenuValueWatcher::UpdateThresholdCheck()', 'QuantityMenu::UpdateDialog()')
    s = edit(s, 'valueSource->FUN_00a011b0(', 'm_pTiles[3]->GetFloat(', 2)
    s = edit(s, 'thresholdSource->FUN_00a011b0(', 'm_pTiles[0]->GetFloat(')
    s = block(s, '// The tile offsets 0x28/0x38/0x3c', 'InterfaceManager* InterfaceManager_GetSingleton();', '')
    s = edit(s, 'Menu* __cdecl Tile_GetMenuByClass(int id);\n', '')
    s = edit(s, 'Menu* old = Tile_GetMenuByClass(', 'Tile* old = Tile_GetMenuByClass(')
    s = edit(s, 'static_cast<SleepWaitMenu*>(tile6->GetMenu())', 'static_cast<QuantityMenu*>(tile6->GetMenu())')
    s = edit(s, 'DAT_011da618->QuantityMenu_IsWellFormedMenu()', 'FnvMenuSix::Complete(DAT_011da618->m_pTiles)')
    s = edit(s, 'DAT_011da614 = afpCallback;',
             'quantityCallback = reinterpret_cast<void (__cdecl*)(int)>(afpCallback);')
    s = block(s, 'void __cdecl SleepWaitRefresh();', '// @fnv 0x007abe40', 'int __cdecl FloatToInt(float);\n\n')
    s = edit(s, 'SleepWaitMenu::HandleSelection(', 'QuantityMenu::HandleSelection(')
    s = edit(s, 'g_pSleepWaitCallback', 'quantityCallback', 2)
    s = edit(s, 'TruncateFloatToInt(fValue)', 'FloatToInt(fValue)')
    s = edit(s, '        SleepWaitRefresh();', '        fnv_007abdf0::QuantityMenu_Close();')
    s = edit(s, '1.0f : kNegOne', '1.0f : -1.0f')
    s = block(s, 'struct QtyMenuStub : public Menu', '// @fnv 0x007abf80', '')
    s = edit(s, 'QtyMenuStub::HandleQuantityKey(int aiButton, int afValue)',
             'QuantityMenu::HandleMenuInput(int aiButton, float)')
    s = edit(s, 'pBarTile->', 'm_pTiles[3]->', 2)
    s = edit(s, 'pScrollTile->', 'm_pTiles[0]->', 8)
    s = edit(s, '->SetFloat(', '->Set(', 6)
    s = edit(s, '->FUN_00700320(', '->Set(', 4)
    s = edit(s, 'tile6->FUN_00a011b0(', 'tile6->GetFloat(', 2)
    s = edit(s, '->Tile_Set(', '->Set(', 3)
    return menu_calls(s)


def menu_calls(s):
    s = edit(s, '->FUN_00726070()', '->GetTile()', 3)
    s = edit(s, '->FUN_00a1dc70(', '->SetTileMenu(')
    s = edit(s, '->FUN_00a1dc20(', '->SetMenuVisibility(')
    return edit(s, '->Tile_Set_00a01350(', '->Set(', 3 if 'QuantityMenu::UpdateDialog()' in s else 6)


def sleep(s):
    s = edit(s, 'int SleepWaitMenu::GetClass_007bfbc0()', 'int SleepWaitMenu::GetClass()')
    s = block(s, 'namespace fnv_007c01b0 {', '// @fnv 0x007c01b0', '''#include "PlayerCharacter.h"
#include "TES.h"
#include "GameTimerRecordGlobals.h"
#include "fnv_win32_menu_six.h"
#include "fnv_win32_menu_registry.h"
#include "fnv_win32_fader.h"
#include "fnv_native_controls.h"

static_assert(sizeof(SleepWaitMenu) == 0x4c && offsetof(SleepWaitMenu, m_pTiles) == 0x28);
static_assert(offsetof(SleepWaitMenu, m_fCameraTransitionTime) == 0x40);
static_assert(offsetof(SleepWaitMenu, m_bState1) == 0x44 && offsetof(SleepWaitMenu, m_bState2) == 0x45);
static_assert(offsetof(SleepWaitMenu, m_bState3) == 0x46 && offsetof(SleepWaitMenu, m_fWaitTime) == 0x48);
extern BGSSaveLoadGame* g_BGSSaveLoadGame;
extern PlayerCharacter* _g_thePlayer;
extern ProcessLists g_processLists;
extern TES* g_TES;
bool __fastcall PlayerCharacter_GetInChargen(const char*);
static SleepWaitMenu* g_pkSleepWaitMenu_011da920;
static int DAT_011da918;
int __cdecl Tile_TextToTrait(const char*);
void __cdecl InterfaceManager_PlayMenuSound(int);
void __cdecl Interface_PlayMenuSound(int);
int __cdecl FloatToInt(float);

''')
    s = block(s, '    if (DAT_011da920)\n', '// Initializes m_fCameraTransitionTime', '''    if (g_pkSleepWaitMenu_011da920)
    {
        if (!g_BGSSaveLoadGame->GetSaveGameLoading())
            g_processLists.Update3DAfterResting();
        if (g_pkSleepWaitMenu_011da920->m_bState2)
            DAT_011d8804->RemoveFader(FADER_ENUM_FADER_BLACK_UNDER_MENUS, false);
        g_pkSleepWaitMenu_011da920->FUN_00726070()->Set(0x1772, 1);
        g_pkSleepWaitMenu_011da920->LoadMenuData();
    }
}

''')
    s = block(s, 'struct DecSnd\n', 'struct DecBox\n', '')
    s = block(s, 'extern DecSnd* DAT_011d8804;', 'void __cdecl FUN_004d5c60(int);', 'extern DecBox DAT_011e0e80;\n')
    s = edit(s, 'void __cdecl SleepWaitMenu_Close();\n', '')
    s = edit(s, 'DoClick_007c0220(int aiID, int apTarget)', 'HandleSelection(int aiID, Tile* apTarget)')
    s = edit(s, '    using fnv_007c0220::DAT_011da918;\n', '')
    s = edit(s, 'apTarget = reinterpret_cast<int>(m_pTiles[aiID]);', 'apTarget = m_pTiles[aiID];')
    s = edit(s, 'DAT_011d8804->FUN_00700960(0, *::FnvGame::Float16.Float());',
             'DAT_011d8804->AddFader(FADER_ENUM_FADER_BLACK_UNDER_MENUS, *::FnvGame::Float16.Float(), false);')
    s = edit(s, '->FUN_00700320(0xfaf, 0);', '->Set(0xfaf, 0);', 2)
    s = block(s, '        // Preserve the original extra argument', '        if (m_bState2 != 0)', '''        // 007C030C pushes the sleep flag for 005C1A00, not the
        // intervening GetFloat. EC62C0 truncates the x87 value.
        {
            const bool sleep = m_bState2;
            const int hours = static_cast<int>(m_pTiles[TI_SCROLLBAR]->GetFloat(DAT_011da918));
            _g_thePlayer->sleepWaitHours = hours + 1;
            _g_thePlayer->sleeping = sleep;
        }
''')
    s = edit(s, 'DAT_011dea3c->PlayerCharacter_GetInChargen()',
             '::PlayerCharacter_GetInChargen(reinterpret_cast<const char*>(_g_thePlayer))')
    s = edit(s, 'DAT_011dea3c->FUN_005c1a00(0, 0);',
             '_g_thePlayer->sleepWaitHours = 0;\n        _g_thePlayer->sleeping = false;')
    s = block(s, 'namespace fnv_007c04d0 {', '// @fnv 0x007c04d0', '')
    s = block(s, 'bool SleepWaitMenu::DoGamepad_007c04d0', '// When the gauge value', '''bool SleepWaitMenu::HandleMenuInput(int aiButton, float)
{
    if (!m_pTiles[TI_WAIT_BUTTON]->IsTrue(0xfaf) || (aiButton != 15 && aiButton != 16))
        return false;
    const float value = m_pTiles[TI_SCROLLBAR]->GetFloat(DAT_011da918);
    m_pTiles[TI_SCROLLBAR]->Set(DAT_011da918, value + (aiButton == 15 ? -2.0f : 2.0f), false);
    m_pTiles[TI_SCROLLBAR]->Poke(Tile_TextToTrait("_SetInCode"), 1.0f);
    return true;
}

''')
    s = block(s, 'void SleepWaitMenu::UpdateGaugeDisplay()', '    char szText[260];',
              'void SleepWaitMenu::UpdateDialog()\n{\n')
    s = edit(s, '->FUN_00a011b0(DAT_011da918)', '->GetFloat(DAT_011da918)', 2)
    s = edit(s, '->IsTraitNonZero(0xfaf)', '->IsTrue(0xfaf)')
    s = block(s, '// OSGlobals returns this input interface;', '// Handles input state flags', '')
    for query in (2, 1):
        s = edit(s, f'DAT_011dea0c->Main_GetControls(15, {query})->Controls_GetUserAction()',
                 f'FnvInput::Action(15, {query})')
    s = edit(s, 'DAT_011dea3c->FUN_0094df60()', '_g_thePlayer->IsSleepingOrResting()')
    s = edit(s, 'DAT_011f6394.FUN_0084d030()', 'g_timeGlobal.fDelta')
    s = block(s, '    DAT_011dea10->TES_RunScripts();', '    SleepWaitMenu_SetTimeText();', '''    g_TES->RunScripts();
    if (_g_thePlayer->hardcoreMode == 1)
        _g_thePlayer->UpdateHardcoreMode();
    _g_thePlayer->PlayerSleep();
    const unsigned hours = _g_thePlayer->sleepWaitHours;
    m_pTiles[TI_SCROLLBAR]->Set(Tile_TextToTrait("_current_value"), static_cast<int>(hours - 1u));
    m_pTiles[TI_SCROLLBAR]->Poke(Tile_TextToTrait("_SetInCode"), 1.0f);
''')
    s = edit(s, 'extern SleepWaitMenu* g_pkSleepWaitMenu_011da920;\n', '')
    s = edit(s, 'int __cdecl ret_1012();\nMenu* __cdecl Tile_GetMenuByClass(int m_uiSoundID);',
             'unsigned int __cdecl ret_1012();')
    s = edit(s, 'Menu* pkOld_ = Tile_GetMenuByClass(', 'Tile* pkOld_ = Tile_GetMenuByClass(')
    s = edit(s, 'pkTileTmp2->Tile_GetMenu()', 'pkTileTmp2->GetMenu()')
    s = edit(s, 'g_pkSleepWaitMenu_011da920->QuantityMenu_IsWellFormedMenu()',
             'FnvMenuSix::Complete(g_pkSleepWaitMenu_011da920->m_pTiles)')
    s = edit(s, 'extern int DAT_011da920;\n', '')
    s = edit(s, '    DAT_011da920 = 0;', '    g_pkSleepWaitMenu_011da920 = nullptr;')
    return menu_calls(s)
