"""Win32 main loop: poll gates and reset writes across a receiver change."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    main = source('src/fallout/misc/main.cpp')
    poll = method(main, 'void FUN_0086f390_shell::TESMain_OnIdle_PollControls()')
    reset = method(main, 'void FUN_008774a0_shell::Main_PerformGameReset(')
    begin = reset[reset.index('    bool bState'):reset.index('    ::PlayerCharacter_StopHeartbeatSound')]
    suspend, = [l for l in reset.splitlines() if 'bool bSaveFlag =' in l]
    finish = reset[reset.index('    ::g_BGSSaveLoadGame->SetGlobalAllowChanges(bSaveFlag);'):]
    owner = source('tools/x64/fnv_native_main.inl')
    prefix = owner[owner.index('struct FUN_0086c160 {'):owner.index('    int state =')] + '};'
    methods = [l for l in owner.splitlines() if l.startswith((
        'void* MainInstance(', 'bool MainActivationFlag(', 'void SetMainActivationFlag('))]
    flags = method(owner, 'void ClearMainResetFlags(void* main)')
    permission = method(source('src/staging/blk_007c0000_od.cpp'),
                        'bool BGSSaveLoadGame::SetGlobalAllowChanges(')
    check('main_loop', '\n'.join([
        '#include <cassert>', '#include <limits>', '#include "fnv_startup_state.h"',
        prefix, 'namespace FnvStartup { static FUN_0086c160* nativeMain;', *methods, flags, '}',
        FIXTURE, permission, poll,
        'void FUN_008774a0_shell::reset(FUN_0086c160& replacement) {', begin, suspend,
        '    assert(!b4 && (g_BGSSaveLoadGame->iGlobalFlags & 1u));',
        '    FnvStartup::nativeMain = &replacement;', finish, TEST,
    ]))


FIXTURE = r'''
struct BGSSaveLoadGame {
    unsigned iGlobalFlags;
    bool SetGlobalAllowChanges(bool);
};
BGSSaveLoadGame save, *g_BGSSaveLoadGame = &save;
struct FUN_008774a0_shell : FUN_0086c160 { void reset(FUN_0086c160&); };
struct FUN_0086f390_shell : FUN_0086c160 { void TESMain_OnIdle_PollControls(); };
struct HotkeyWheelDisplay {} controls;
int phase, clears;
namespace FnvInput {
void Poll() { assert(!phase); ++phase; }
HotkeyWheelDisplay* Instance() { assert(phase == 2); ++phase; return &controls; }
void ClearActions() { assert(phase == 4); ++clears; }
}
struct Clock {
    float GetRealTimeSeconds() { assert(phase == 1); ++phase; return 0.125f; }
} g_timeGlobal;
void UpdateHotkeys_00a257c0(HotkeyWheelDisplay* obj, float elapsed) {
    assert(phase == 3 && obj == &controls && elapsed == 0.125f);
    ++phase;
}
struct Player {
    float fVATSTimer;
    bool gate;
    bool HasHealth(bool test) { assert(!test); return gate; }
} player, *_g_thePlayer = &player;
struct VATS { int eMode; } DAT_011f2250;
bool opening, visible, start;
bool Interface_IsPipboyOpening() { return opening; }
bool Interface_IsMenuIDVisible(int id, unsigned mask) { assert(id == 1001 && !mask); return visible; }
bool IsStartMenuFlag1Set() { return start; }
'''

TEST = r'''
int main() {
    for (unsigned bits = 0; bits != 4; ++bits) {
        FUN_008774a0_shell original{};
        FUN_0086c160 replacement{};
        original.b4 = (bits & 2) != 0;
        replacement.b4 = !original.b4;
        replacement.quitGame = replacement.b5 = replacement.b6 = true;
        replacement.exitToMainMenu = original.exitToMainMenu = original.b5 = true;
        FnvStartup::nativeMain = &original;
        save.iGlobalFlags = 0xc8 | (bits & 1);
        original.reset(replacement);
        assert(save.iGlobalFlags == (0xc8 | (bits & 1)));
        assert(!original.b4 && original.exitToMainMenu && original.b5);
        assert(replacement.b4 == ((bits & 2) != 0));
        assert(!replacement.exitToMainMenu && !replacement.b5 && replacement.quitGame && replacement.b6);
    }
    FUN_0086f390_shell loop{};
    const float timers[] = {1, 0, -1, std::numeric_limits<float>::quiet_NaN()};
    for (unsigned bits = 0; bits != 64; ++bits) {
        for (float t : timers) {
            phase = clears = 0;
            loop.b6 = (bits & 1) != 0;
            player.gate = (bits & 2) != 0;
            DAT_011f2250.eMode = (bits & 4) ? 4 : 3;
            opening = (bits & 8) != 0;
            visible = (bits & 16) != 0;
            start = (bits & 32) != 0;
            player.fVATSTimer = t;
            loop.TESMain_OnIdle_PollControls();
            const bool expected = !(bits & 51) && (opening || ((bits & 4) && t != 1));
            assert(phase == 4 && clears == int(expected));
        }
    }
}
'''


if __name__ == '__main__':
    run()
