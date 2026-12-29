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
    bodies = '\n'.join(method(ui, sign) for sign in (
        'bool InterfaceManager::TESTextureList_GetTextureCount()',
        'void Interface_CreateMainMenu()',
        'void Interface_CloseContainer()',
    ))
    with TemporaryDirectory(prefix='fnv-ui-check-') as tmp:
        cpp = Path(tmp) / 'ui.cpp'
        cpp.write_text(r'''
#include <cassert>
struct InterfaceManager {
    bool bStateFlag0;
    unsigned char guard;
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
            print(f'Win32 /{opt}: 1,024 interface presence, flag and neighbor combinations passed')


if __name__ == '__main__':
    run()
