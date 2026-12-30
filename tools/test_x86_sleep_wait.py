"""Exercise the real Win32 rest clock, menu entry points and tile logic with controlled services."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_sleep_wait import UI, MENUS


def run():
    rest = (ROOT / 'tools/x64/fnv_win32_sleep.inl').read_text()
    actor = source('src/fallout/ai/actor.cpp')
    check('rest_hour', '\n'.join([r'''
#include <cassert>
#include <string>
using std::string;
static string calls;
namespace ActorValue { enum Index : int {}; }
namespace FnvTime {
    float minutes;
    double Scale() { return 30; }
    float MinutesPassed() { return minutes; }
    void Update(float f) { assert(f == 120); calls += 't'; }
}
namespace FnvGame {
    struct Setting { float n; float* Float() { return &n; } };
    Setting Float812{4}, Float813{6}, Float814{8}, Float815{10};
}
struct { float fDelta; } g_timeGlobal{0.25f};
struct Audio { void SetAudioState(int a) { assert(a == 4); calls += 'a'; } } audio;
Audio* BSAudio_QInstance() { return &audio; }
struct World {
    World* GetSky() { return this; }
    void Update(float f) { assert(f == 0.25f); calls += 's'; }
} world, *g_TES = &world;
struct {
    bool m_bFirstOfThreeFlags = true;
    struct {
        void Lock(void* p) { assert(!p); calls += '['; }
        void Unlock() { calls += ']'; }
    } kUpdateLock;
    float ProcessLists_GetSystemTimeClock() { return 5; }
    void AdvanceProcessLists(float t) { assert(t == 125); calls += 'p'; }
    void MiddleHighProcess_CalculateLightValue(float t, bool b) { pass(t,b,'1'); }
    void ProcessLists_UpdateMiddleHighList(float t, bool b) { pass(t,b,'2'); }
    void UpdateLowListProcessLists(float t, bool b) { pass(t,b,'3'); }
    void UpdateLowProcesses(float t, bool b) { pass(t,b,'4'); }
    void pass(float t, bool b, char c) { assert(t == 3600 && b); calls += c; }
    void UpdateTheCrimeList() { calls += 'c'; }
} g_processLists;
bool chargen;
bool PlayerCharacter_GetInChargen(const char*) { return chargen; }
struct Actor {
    void** table;
    float GetTemporaryActorValue(ActorValue::Index av) { return av == 16 ? -9.f : 3.f; }
    void RestoreActorValue(int av, float n) {
        assert(n == (av == 16 ? 10.f : 1000.f));
        calls += char(av);
    }
    void RestoreFullHealthAndConditions();
};
struct PlayerCharacter : Actor {
    int hardcoreMode, sleepWaitHours, m_ucValueAt680;
    bool sleeping, resetHardcoreTimer;
    float sleepNeed, applied;
    void PlayerSleep();
    void UpdateHardcoreMode();
    void InterruptCast() { calls += 'i'; }
    void UpdateActiveEffects(float t) { assert(t == 120); calls += 'e'; }
    void RestoreHealth(float t) { assert(t == 120); calls += 'h'; }
    float GetCurrentActorValue(ActorValue::Index av) { assert(av == 75); return sleepNeed; }
    void ForceActorValue(ActorValue::Index av, float n, int z) {
        assert(av == 75 && !z); applied = n; calls += 'f';
    }
    void ConfigureActorState(bool a, bool b) { assert(a && !b); calls += 'r'; }
} p, *_g_thePlayer = &p;
void __fastcall capture(PlayerCharacter* self, void*, int av, int n, Actor* source) {
    assert(self == &p && !source);
    calls += char(av);
    calls += char('0' + n);
}
''', method(actor, 'void Actor::RestoreFullHealthAndConditions()'),
        rest[rest.index('namespace FnvRest {'):], r'''
int main() {
    void* slots[237]{};
    slots[236] = reinterpret_cast<void*>(&capture);
    p.table = slots;
    p.sleepWaitHours = 2;
    p.sleeping = true;
    p.PlayerSleep();
    assert(calls == "aipt[1234]hscr" && p.sleepWaitHours == 1 && p.sleeping);
    calls.clear();
    p.PlayerSleep();
    assert(calls == "aipt[1234]hscr\x10\x1f\x1d\x1e\x1b\x1c\x1a\x19");
    assert(!p.sleepWaitHours && !p.sleeping);
    calls.clear();
    chargen = true;
    p.sleepWaitHours = 1;
    p.PlayerSleep();
    assert(calls == "aiptehscr");
    calls.clear();
    chargen = false;
    g_processLists.m_bFirstOfThreeFlags = false;
    p.hardcoreMode = 1;
    p.sleeping = true;
    p.sleepWaitHours = 2;
    p.sleepNeed = 3;
    p.PlayerSleep();
    assert(calls == "aipthfscr" && p.applied == -3);
    calls.clear();
    p.sleepNeed = 20;
    p.PlayerSleep();
    assert(calls == "aipthfscr" && p.applied == -10 && !p.sleeping);
    calls.clear();
    FnvTime::minutes = 10;
    p.UpdateHardcoreMode();
    p.m_ucValueAt680 = 4;
    FnvTime::minutes = 22;
    p.UpdateHardcoreMode();
    assert(calls.empty());
    p.m_ucValueAt680 = 0;
    p.UpdateHardcoreMode();
    assert(calls == "I6K4J3");
    calls.clear();
    p.sleeping = true;
    FnvTime::minutes = 25;
    p.UpdateHardcoreMode();
    assert(calls == "I1");
    p.sleeping = false;
    FnvTime::minutes = 26;
    p.UpdateHardcoreMode();
    assert(calls == "I1J1");
    p.resetHardcoreTimer = true;
    FnvTime::minutes = 50;
    p.UpdateHardcoreMode();
    assert(calls == "I1J1" && !p.resetHardcoreTimer);
}
''']))

    sleep = source(MENUS + 'sleepwaitmenu.cpp')
    quantity = source(MENUS + 'quantitymenu.cpp')
    tile = source('src/bsmenu/tile.cpp')
    check('rest_menu', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <string>
#include <limits>
#include "fnv_win32_menu_six.h"
static std::string events;
static int DAT_011da918 = 10;
static bool loading, console, chargen;
struct SleepWaitMenu;
struct Tile {
    struct Value { float fValue; } enabled{};
    float gauge{};
    bool absent{};
    Value* GetValue(int id) { assert(id == 0xfaf); return absent ? nullptr : &enabled; }
    float GetFloat(int id) { assert(id == 10 || id == 0xfc4); return gauge; }
    void Set(int id, int n) {
        if (id == 10) { gauge = float(n); events += 'i'; }
        else if (id == 0xfaf) { assert(!n); enabled.fValue = 0; events += '-'; }
        else { assert(id == 0x1772 && n == 1); events += 'x'; }
    }
    void Set(int id, float n, bool notify) {
        if (id == 10) { assert(!notify); gauge = n; events += 'g'; }
        else { assert(notify && id == 11); events += n == 1 ? '1' : '0'; }
    }
    void Poke(int, float);
    bool IsTrue(int);
    SleepWaitMenu* menu{};
    SleepWaitMenu* GetMenu() { return menu; }
} tiles[6], root, *visible;
struct SleepWaitMenu {
    enum {TI_SCROLLBAR = 1, TI_WAIT_BUTTON = 4};
    Tile* m_pTiles[6]{};
    bool m_bState1{}, m_bState2{}, m_bState3{};
    float m_fCameraTransitionTime{};
    Tile* GetTile() { return &root; }
    void LoadMenuData() { events += 'l'; }
    void HandleSelection(int, Tile*);
    bool HandleMenuInput(int, float);
    bool UpdateSleep();
} m, *g_pkSleepWaitMenu_011da920 = &m;
struct QuantityMenu {
    Tile* m_pTiles[6]{};
    void HandleSelection(int, Tile*);
} q;
static int chosen;
void record(int n) { chosen = n; events += 'q'; }
static auto quantityCallback = &record;
namespace fnv_007abdf0 { void QuantityMenu_Close() { events += 'Q'; } }
int FloatToInt(float n) { return int(std::nearbyint(n)); }
float BSMAX_00404010(float x,float y) { return x > y ? x : y; }
float BSMIN(float x,float y) { return x < y ? x : y; }
unsigned ret_1012() { return 1012; }
Tile* Tile_GetMenuByClass(unsigned id) { assert(id == 1012); return visible; }
struct Manager { bool bStateFlag0; } manager, *current;
Manager* InterfaceManager_GetSingleton() { return current; }
namespace FnvInput {
    bool press, release;
    bool Action(int id, int what) {
        assert(id == 15 && (what == 1 || what == 2));
        return what == 2 ? press : release;
    }
}
struct { float fDelta; } g_timeGlobal;
struct Game { void RunScripts() { events += 's'; } } game, *g_TES = &game;
struct Player {
    int sleepWaitHours, hardcoreMode;
    bool sleeping;
    bool IsSleepingOrResting() { return sleepWaitHours > 0; }
    void PlayerSleep() { --sleepWaitHours; events += 'h'; }
    void UpdateHardcoreMode() { events += 'n'; }
} p, *_g_thePlayer = &p;
bool PlayerCharacter_GetInChargen(const char*) { return chargen; }
bool Interface_IsConsoleVisible() { return console; }
void SleepWaitMenu_SetTimeText() { events += 't'; }
int Tile_TextToTrait(const char* s) {
    if (!strcmp(s, "_current_value")) return 10;
    assert(!strcmp(s, "_SetInCode"));
    return 11;
}
struct Save { bool GetSaveGameLoading() { return loading; } } save, *g_BGSSaveLoadGame = &save;
struct { void Update3DAfterResting() { events += 'u'; } } g_processLists;
namespace FnvGame { struct { float t = 0.75f; float* Float() { return &t; } } Float16; }
enum { FADER_ENUM_FADER_BLACK_UNDER_MENUS };
struct Fade {
    void AddFader(int i, float t, bool b) { assert(!i && t == 0.75f && !b); events += 'a'; }
    void RemoveFader(int i, bool b) { assert(!i && !b); events += 'r'; }
} fade, *DAT_011d8804 = &fade;
void InterfaceManager_PlayMenuSound(int n) { events += char('0' + n); }
namespace fnv_007c0220 {
    struct Gate { bool v; bool* FUN_00408d60() { return &v; } } DAT_011d89f0{true}, DAT_011d8974{};
    struct Saver { void ResetAndUpdate() { events += 'b'; } } saver, *DAT_011de134 = &saver;
    void FUN_004d5c60(int n) { assert(n == 0x17); events += 'c'; }
    struct {
        void ProcessLists_StopAllActorsInDialog() { events += 'd'; }
        void ProcessLists_KillAllProjectiles() { events += 'k'; }
    } DAT_011e0e80;
}
''', method(tile, 'bool Tile::IsTrue('), method(tile, 'void Tile::Poke('),
        method(sleep, 'void SleepWaitMenu_Close()\n{'),
        method(sleep, 'void SleepWaitMenu::HandleSelection('),
        method(sleep, 'bool SleepWaitMenu::HandleMenuInput('),
        method(sleep, 'bool SleepWaitMenu::UpdateSleep('),
        method(source(UI + 'interface.cpp'), 'bool SleepWaitMenu_UpdateSleeping()\n{'),
        method(quantity, 'void QuantityMenu::HandleSelection('), r'''
int main() {
    using namespace FnvMenuSix;
    assert(!Complete(m.m_pTiles));
    for (int i = 0; i < 6; ++i) {
        Assign(m.m_pTiles, i, &tiles[i]);
        Assign(q.m_pTiles, i, &tiles[i]);
    }
    Assign(m.m_pTiles, -1, nullptr);
    Assign(m.m_pTiles, 6, nullptr);
    assert(Complete(m.m_pTiles) && !m.m_bState1);
    auto& bar = tiles[1];
    auto& button = tiles[4];
    button.absent = true;
    assert(!button.IsTrue(0xfaf));
    button.absent = false;
    for (float f : {0.f, -0.f, -1.f, 0.5f, std::numeric_limits<float>::infinity(),
                    std::numeric_limits<float>::quiet_NaN()}) {
        button.enabled.fValue = f;
        assert(button.IsTrue(0xfaf) == (f != 0.f));
    }
    button.enabled.fValue = 0;
    button.absent = true;
    assert(!m.HandleMenuInput(15, 0));
    button.absent = false;
    assert(!m.HandleMenuInput(16, 0));
    button.enabled.fValue = -1;
    bar.gauge = 1.75f;
    assert(!m.HandleMenuInput(17, 0));
    assert(m.HandleMenuInput(16, 0) && bar.gauge == 3.75f);
    assert(m.HandleMenuInput(15, 0) && bar.gauge == 1.75f);
    assert(events == "g10g10");
    events.clear();
    m.m_bState2 = true;
    m.HandleSelection(4, nullptr);
    assert(events == "1ba--cdk" && p.sleeping && p.sleepWaitHours == 2);
    events.clear();
    g_timeGlobal.fDelta = 0.5f;
    assert(!SleepWaitMenu_UpdateSleeping());
    visible = &root;
    root.menu = &m;
    assert(!SleepWaitMenu_UpdateSleeping());
    current = &manager;
    assert(!SleepWaitMenu_UpdateSleeping() && !m.m_fCameraTransitionTime);
    current->bStateFlag0 = true;
    assert(!SleepWaitMenu_UpdateSleeping() && m.m_fCameraTransitionTime == 0.5f);
    p.hardcoreMode = 0x101;
    assert(SleepWaitMenu_UpdateSleeping() && events == "shi10t" && bar.gauge == 0);
    events.clear();
    p.hardcoreMode = 1;
    g_timeGlobal.fDelta = 2.25f;
    assert(SleepWaitMenu_UpdateSleeping() && events == "snhi10t" && bar.gauge == -1);
    assert(!m.m_fCameraTransitionTime);
    events.clear();
    loading = true;
    assert(!SleepWaitMenu_UpdateSleeping() && events == "2rxl" && !p.sleeping);
    events.clear();
    m.m_bState2 = false;
    chargen = true;
    bar.gauge = 3;
    m.HandleSelection(4, nullptr);
    assert(events == "1--k" && !p.sleeping && p.sleepWaitHours == 4);
    events.clear();
    g_timeGlobal.fDelta = 0;
    FnvInput::press = true;
    assert(!m.UpdateSleep() && m.m_bState3);
    FnvInput::press = false;
    FnvInput::release = true;
    loading = false;
    console = true;
    assert(!m.UpdateSleep() && events.empty());
    console = false;
    assert(!m.UpdateSleep() && events == "2uxl" && !p.sleepWaitHours);
    events.clear();
    tiles[3].gauge = 2.75f;
    q.HandleSelection(4, nullptr);
    assert(chosen == 3);
    q.HandleSelection(5, nullptr);
    assert(!chosen && events == "qQqQ");
}
''']))


if __name__ == '__main__':
    run()
