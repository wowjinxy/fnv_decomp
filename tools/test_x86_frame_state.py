"""Check Win32 cached UI flags, actor transition, and signed fade threshold."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    main = source('src/fallout/misc/main.cpp')
    fade = source('src/bsshader/bsfadenode.cpp')
    counter = source('src/fallout/ai/mobileobject.cpp')
    script = source('src/fallout_shared/tesscriptfunctions.cpp')
    idle = method(main, 'void MainLoop::Main_OnIdle()')
    snapshots = [l.strip() for l in idle.splitlines()
                 if l.startswith(tuple('    FnvFrame::' + name + ' = ' for name in
                                       ('MenuMode', 'InDialog', 'InPauseFade', 'ConsoleVisible')))]
    assert len(snapshots) == 8 and snapshots[:4] == snapshots[4:]
    first = idle.index('    ++FnvFrame::FrameCount;')
    body = idle[first:idle.index('    TESMain_OnIdle_UpdateTimer();', first)]
    owners = [l for l in (main + '\n' + fade).splitlines()
              if l.startswith(('bool FnvFrame::', 'unsigned FnvFrame::', 'int FnvFrame::',
                               'static bool g_bB86F190Pending', 'float PoolElapsed = ',
                               'unsigned char NextPool = ', 'float IdleArgument = '))]
    hooks = [l for l in main.splitlines() if ' IdleHook_' in l and '{' in l]
    assert len(hooks) == 2
    pool = idle[idle.index('    PoolElapsed +='):idle.rindex('}')]
    stale, = [l for l in fade.splitlines() if 'if (unkc8 < static_cast<int>(FnvFrame::ActiveFrame' in l]
    with TemporaryDirectory(prefix='fnv-frame-') as tmp:
        cpp = Path(tmp) / 'frame.cpp'
        cpp.write_text(r'''
#include <cassert>
#include "fnv_win32_frame_state.h"
int flags, openingCalls, actorUpdates;
bool Interface_IsInMenuMode() { return flags & 1; }
bool Interface_IsPipboyOpening() { ++openingCalls; return flags & 2; }
bool Interface_InDialog() { return flags & 4; }
bool Interface_IsConsoleVisible() { return flags & 16; }
#include "FADER_ENUM.h"
struct Fader { bool HasFader(FADER_ENUM index) { assert(index == FADER_ENUM_FADER_TO_BLACK); return flags & 8; } };
Fader fader, *DAT_011d8804 = &fader;
struct B86F190Process { void FUN_00483710() { ++actorUpdates; } } process;
struct B86F190Actor {
    bool FUN_00931850() { return false; }
    bool GetNiNode() { return true; }
    B86F190Process* GetProcess() { return &process; }
} player, *g_thePlayer = &player;
struct B86F190ActorList {
    unsigned GetCount(int) { return 0; }
    B86F190Actor* GetAt(unsigned) { assert(false); return nullptr; }
} actors;
struct Manager { B86F190ActorList* GetActors() { return &actors; } } g_kB86F190Manager;
struct B86F190Owner { void TESMain_OnIdle_FixActorBones(); };
''' + '\n'.join(owners + [
            method(main, 'void BSFadeNode_IncFadeCounter()'),
            method(main, 'void B86F190Owner::TESMain_OnIdle_FixActorBones()'),
            method(counter, 'int __cdecl Main_QFrameCount()'),
            method(script, 'bool TESMain_GetIsInPauseFade()'),
        ]) + r'''
void snapshot() {
''' + '\n'.join(snapshots[:4]) + r'''
}
void advance() {
''' + body + r'''
}
struct Hooks {
''' + '\n'.join(hooks) + r'''
};
struct { float fDelta; } g_timeGlobal;
struct PlayerCharacter { bool IsVanityMode() const; } camera;
bool DAT_011e07b8;
PlayerCharacter* _g_thePlayer;
''' + method(source('src/fallout/ai/playercharacter.cpp'), 'bool PlayerCharacter::IsVanityMode() const') + r'''
unsigned last = 256, sorts;
void MemoryPool_SortFreeBlocks(unsigned index) {
    assert(PoolElapsed == 0 && NextPool == (index + 1) % 256);
    ++sorts;
    last = index;
}
void maintain() {
''' + pool + r'''
}
bool expired(int unkc8) {
''' + stale + r''' return true;
    return false;
}
int main() {
    using namespace FnvFrame;
    Hooks hooks;
    assert(IdleArgument == 0.5f && !hooks.IdleHook_0086A830(IdleArgument));
    hooks.IdleHook_00483710();
    assert(!NextPool && !PoolElapsed && !TrackingUpdates);
    g_timeGlobal.fDelta = 44.75f;
    maintain();
    assert(!sorts && PoolElapsed == 44.75f);
    g_timeGlobal.fDelta = 0.25f;
    maintain();
    assert(sorts == 1 && last == 0);
    _g_thePlayer = &camera;
    maintain();
    assert(sorts == 1 && PoolElapsed == 0.25f);
    DAT_011e07b8 = true;
    maintain();
    assert(sorts == 2 && last == 1);
    _g_thePlayer = nullptr;
    flags = 1;
    for (unsigned i = 2; i <= 256; ++i) {
        maintain();
        assert(last == i % 256 && sorts == i + 1);
    }
    assert(Main_QFrameCount() == 1 && !ActiveFrame && !MenuMode && !InDialog);
    assert(!ConsoleVisible && !TESMain_GetIsInPauseFade() && !expired(0));
    B86F190Owner owner;
    unsigned frames = 1, active = 0;
    for (flags = 0; flags < 32; ++flags) {
        openingCalls = 0;
        snapshot();
        const bool menu = (flags & 3) != 0;
        assert(MenuMode == menu && openingCalls == !(flags & 1));
        assert(InDialog == !!(flags & 4) && ConsoleVisible == !!(flags & 16));
        assert(TESMain_GetIsInPauseFade() == !!(flags & 8));
        TrackingUpdates = 75;
        advance();
        assert(!TrackingUpdates);
        ++frames;
        if (!menu) ++active;
        assert(Main_QFrameCount() == int(frames) && ActiveFrame == active);
    }
    for (int i = 0; i < 2; ++i) {
        MenuMode = true;
        owner.TESMain_OnIdle_FixActorBones();
        assert(actorUpdates == i);
        MenuMode = false;
        owner.TESMain_OnIdle_FixActorBones();
        owner.TESMain_OnIdle_FixActorBones();
        MenuMode = true;
        owner.TESMain_OnIdle_FixActorBones();
        assert(actorUpdates == i + 1);
    }
    MenuMode = false;
    ActiveFrame = 20;
    assert(!expired(0) && expired(-1));
    advance();
    assert(expired(0) && !expired(1));
    FrameCount = ActiveFrame = ~0u;
    advance();
    assert(Main_QFrameCount() == 0 && ActiveFrame == 0 && !expired(0));
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 frame state test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: UI, actor tracking reset, frame hooks, pool timer/index and fade cutoff passed')


if __name__ == '__main__':
    run()
