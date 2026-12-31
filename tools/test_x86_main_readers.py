"""Win32 Main receiver, thread, reset flag, and VATS action routing."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_main_readers import MENU, MOVIE, VATS


def run():
    owner = source('tools/x64/fnv_native_main.inl')
    movie = method(source(MOVIE), 'unsigned int BGSMoviePlayer::GetUptimeMilliseconds()')
    # Use the real flag/handle/thread fields; no devices, task queues or renderer.
    start = owner.index('struct FUN_0086c160 {')
    prefix = owner[start:owner.index('    int state =', start)] + '};'
    getters = [line for line in owner.splitlines() if line.startswith((
        'void* MainInstance(', 'void* MainWindow(', 'unsigned int MainThread(',
        'bool MainWillReset(', 'void RequestMainMenu('))]
    assert len(getters) == 5
    request, = (line for line in source(MENU + 'startmenu_rtm_variant.cpp').splitlines()
                if 'FnvStartup::RequestMainMenu(' in line)
    assert source(MENU + 'loadingmenu.cpp').count('FnvStartup::MainWillReset(FnvStartup::MainInstance())') == 3
    clear, = (line for line in source(VATS + '.cpp').splitlines() if '->Controls_ClearUserAction(' in line)
    implementation = method(source('src/staging/blk_00a20000_od.cpp'),
                            'void InputManager::Controls_ClearUserAction(int offset)')
    check('main_readers', '\n'.join([
        '#include <cassert>', '#include <cstring>', '#include "fnv_startup_state.h"',
        prefix, 'namespace FnvStartup { static FUN_0086c160* nativeMain;', *getters, '}',
        'struct BGSMoviePlayer { unsigned int GetUptimeMilliseconds(); };', movie,
        FIXTURE, implementation, 'void request() {', request, '}', 'void clearAction() {', clear, '}', TEST,
    ]))


FIXTURE = r'''
unsigned char DAT_011f35ae, DAT_011f35af;
short DAT_011f35b0, DAT_011f35b2, DAT_011f35b4, DAT_011f35b6;
unsigned short DAT_011f35ac;
class InputManager {
public:
    alignas(4) unsigned char raw[0x1c04];
    void Controls_ClearUserAction(int);
};
namespace FnvInput {
InputManager input;
InputManager* Instance() { return &input; }
}
'''


TEST = r'''
int main() {
    using namespace FnvStartup;
    BGSMoviePlayer movie;
    assert(movie.GetUptimeMilliseconds() == 0);
    FUN_0086c160 game{};
    nativeMain = &game;
    game.arg1 = &movie;
    game.arg2 = &game;
    game.thread = 0x81234567u;
    game.active = true;
    assert(MainWindow(MainInstance()) == &movie && movie.GetUptimeMilliseconds() == game.thread);
    assert(!MainWillReset(&game));
    auto expected = game;
    expected.exitToMainMenu = true;
    request();
    request();
    assert(MainWillReset(&game) && !memcmp(&game, &expected, sizeof(game)));

    auto& input = FnvInput::input;
    memset(input.raw, 0x55, sizeof(input.raw));
    for (int row = 0; row < 4; ++row)
        input.raw[0x1b94 + 28 * row + 6] = static_cast<unsigned char>(row + 2);
    auto after = input;
    after.raw[0x18f8 + 2] = after.raw[0x1b30 + 3] = after.raw[0x64 + 4] = 0;
    DAT_011f35ac = DAT_011f35ae = DAT_011f35b4 = 1;
    clearAction();
    assert(!memcmp(input.raw, after.raw, sizeof(input.raw)));
    assert(!DAT_011f35ac && !DAT_011f35ae && !DAT_011f35b4);
    memset(input.raw, 0xff, sizeof(input.raw));
    after = input;
    clearAction();
    assert(!memcmp(input.raw, after.raw, sizeof(input.raw)));
}
'''


if __name__ == '__main__':
    run()
