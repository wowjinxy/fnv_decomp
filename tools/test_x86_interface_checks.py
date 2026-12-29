"""Isolate UI readiness from actual startup and container services."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    ui = source('src/fallout/interface/interface.cpp')
    main = source('src/fallout/misc/main.cpp')
    low, = (line.strip() for line in main.splitlines()
            if 'if (static_cast<signed char>(::InterfaceManager_GetSingleton()->uiCurrentMode)' in line)
    bodies = '\n'.join(method(ui, sign) for sign in (
        'bool InterfaceManager::TESTextureList_GetTextureCount()',
        'void Interface_CreateMainMenu()',
        'void Interface_CloseContainer()',
    ))
    bodies += '\n' + '\n'.join(method(ui, 'bool ' + name + '()\n{') for name in (
        'InterfaceManager::IsInMenuMode', 'Interface_IsInMenuMode',
        'Interface_IsPipboyOpening', 'DialogMenu_IsDialogActive', 'Interface_InDialog',
    ))
    with TemporaryDirectory(prefix='fnv-ui-check-') as tmp:
        cpp = Path(tmp) / 'ui.cpp'
        cpp.write_text(r'''
#include <cassert>
#include "fnv_win32_ui_queries.h"
bool DAT_011d9514;
struct InterfaceManager {
    bool bStateFlag0;
    unsigned char guard;
    unsigned uiCurrentMode, uiPipboyMode;
    bool IsInMenuMode();
    bool TESTextureList_GetTextureCount();
} manager;
int reads, opens, closes;
bool present;
InterfaceManager* InterfaceManager_GetSingleton() {
    ++reads;
    return present ? &manager : nullptr;
}
struct StartMenu {
    static bool Create(bool inGame, bool reload) {
        assert(!inGame && !reload);
        ++opens;
        return false;
    }
};
struct ContainerMenu { static void Close() { ++closes; } };
''' + bodies + r'''
bool checkIdle(bool differentMenu) {
    ''' + low + r'''
        return true;
    return false;
}
int main() {
    for (unsigned n = 0; n < 1024; ++n) {
        present = (n & 1) != 0;
        manager.bStateFlag0 = (n & 2) != 0;
        manager.guard = static_cast<unsigned char>(n >> 2);
        reads = opens = closes = 0;
        assert(manager.TESTextureList_GetTextureCount() == manager.bStateFlag0);
        Interface_CreateMainMenu();
        Interface_CloseContainer();
        assert(reads == (present ? 4 : 2));
        assert(opens == int(present && manager.bStateFlag0) && closes == opens);
        const bool ready = present && manager.bStateFlag0;
        for (unsigned high = 0; high <= 256; high += 256) {
            manager.uiCurrentMode = manager.uiPipboyMode = high | manager.guard;
            assert(Interface_IsInMenuMode() == (ready && manager.uiCurrentMode != 1));
            if (present) {
                assert(Interface_IsPipboyOpening() == (manager.uiPipboyMode == 2));
                assert(checkIdle(false) == (manager.guard == 3));
                assert(!checkIdle(true));
            }
        }
        DAT_011d9514 = false;
        assert(!Interface_InDialog());
        DAT_011d9514 = true;
        assert(Interface_InDialog() == ready);
        assert(manager.guard == (n >> 2));
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 interface state test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 1,024 interface, menu mode, Pip-Boy and live dialogue cases passed')


if __name__ == '__main__':
    run()
