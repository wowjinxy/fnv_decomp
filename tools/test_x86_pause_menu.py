"""Win32 pause query and the menu conditions that must evaluate it in order."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    start = source('src/fallout/interface/menus/startmenu.cpp')
    manager = source('src/fallout/interface/interfacemanager.cpp')
    player = source('src/fallout/ai/playercharacter.cpp')
    methods = '\n'.join([
        method(start, 'bool StartMenu::IsFlagSet(Flag aFlag)'),
        method(player, 'bool __cdecl IsStartMenuFlag1Set()'),
        method(manager, 'bool __cdecl StartMenu_MainMenuIsActive()'),
    ])
    back = next(l.strip() for l in start.splitlines()
                if 'if (::IsStartMenuFlag1Set() && !DAT_011daac0->IsFlagSet(' in l)
    pick = next(l.strip() for l in manager.splitlines()
                if 'if (m_pkController && (m_pkController->GetMode(),' in l)
    with TemporaryDirectory(prefix='fnv-pause-') as tmp:
        cpp = Path(tmp) / 'pause.cpp'
        cpp.write_text(r'''
#include "fnv_win32_pause_menu.h"
#include <cassert>
#include <cstring>
#include <initializer_list>
struct StartMenu {
    enum Flag { FLAG_1 = 1, FLAG_FORCE_RELOAD = 4 };
    unsigned char pad[0x1a8];
    unsigned uiFlags, guard;
    bool IsFlagSet(Flag);
};
StartMenu* DAT_011daac0;
''' + methods + r'''
struct Controller {
    StartMenu* next;
    int calls;
    virtual void* GetMode() {
        ++calls;
        DAT_011daac0 = next;
        return nullptr;
    }
};
bool pick(Controller* m_pkController) {
    ''' + pick + r''' return true;
    return false;
}
bool back() {
    ''' + back + r''' return true;
    return false;
}
int main() {
    assert(!IsStartMenuFlag1Set() && !StartMenu_MainMenuIsActive() && !back() && !pick(nullptr));
    StartMenu menu{}, other{};
    other.uiFlags = 1;
    menu.guard = 0xa53b77fa;
    for (unsigned i = 0; i < 32; ++i)
    for (unsigned extra : {0u, 1u, 4u, 5u, ~0u}) {
        menu.uiFlags = (1u << i) | extra;
        const StartMenu copy = menu;
        const bool active = (menu.uiFlags & 1) != 0;
        DAT_011daac0 = &menu;
        assert(IsStartMenuFlag1Set() == active);
        assert(StartMenu_MainMenuIsActive() == !active);
        assert(back() == (active && !(menu.uiFlags & 4)));
        assert(!pick(nullptr));
        Controller c{};
        c.next = nullptr;
        assert(!pick(&c) && c.calls == 1);
        assert(!StartMenu_MainMenuIsActive());
        c.next = &other;
        assert(pick(&c) && c.calls == 2);
        assert(!StartMenu_MainMenuIsActive());
        c.next = &menu;
        assert(pick(&c) == active && c.calls == 3);
        assert(!std::memcmp(&menu, &copy, sizeof(menu)));
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 pause menu test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: absent menu, 160 flag cases and controller order passed')


if __name__ == '__main__':
    run()
