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
    manager = source('src/fallout/interface/interfacemanager.cpp')
    console = source('src/fallout/interface/menuconsole.cpp')
    request, = [l for l in manager.splitlines() if l.startswith('static unsigned char s_consoleRequest =')]
    first = main.index('    if (TESMain_GetOpenConsole())')
    consume = main[first:main.index('\n    }', first) + 6]
    first = manager.index('    bool tempMemContext = false;\n    if (TESMain_GetOpenConsole())')
    check = manager[first:manager.index('\n    if (pcontrols->SetHotkeyItem(0x1d', first)]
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
    bodies += '\n' + '\n'.join([
        method(manager, 'int InterfaceManager::GetTopEnterStackEntry()'),
        method(manager, 'int InterfaceManager::GetMenuStackEntry(int index)'),
        method(ui, 'int Interface_GetTopMenuID()'),
        method(ui, 'int Interface_GetMenuID(int aiIndex)'),
        method(ui, 'unsigned int NiVertexColorProperty_GetType()\n{'),
    ])
    with TemporaryDirectory(prefix='fnv-ui-check-') as tmp:
        cpp = Path(tmp) / 'ui.cpp'
        cpp.write_text(r'''
#include <cassert>
#include "fnv_win32_ui_queries.h"
#include "fnv_win32_console_request.h"
#include "fnv_win32_menu_stack.h"
bool DAT_011d9514;
struct InterfaceManager {
    bool bStateFlag0;
    unsigned char guard;
    unsigned uiCurrentMode, uiPipboyMode;
    unsigned auiMenuStack[10];
    int GetTopEnterStackEntry();
    int GetMenuStackEntry(int index);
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
struct ConsoleManager {
    char cVisible;
    bool IsConsoleActive();
    static ConsoleManager* Instance(bool create);
} console;
''' + '\n'.join([bodies, request,
            method(manager, 'unsigned char __cdecl TESMain_GetOpenConsole()\n{'),
            method(manager, 'void TESMain_SetOpenConsole(unsigned char value)\n{'),
            method(console, 'bool ConsoleManager::IsConsoleActive()'),
        ]) + r'''
int requests;
void Interface_OpenConsole() {
    assert(!TESMain_GetOpenConsole());
    ++requests;
}
ConsoleManager* ConsoleManager::Instance(bool create) {
    assert(create && !TESMain_GetOpenConsole());
    return &console;
}
void consumeRequest() {
''' + consume + r'''
}
bool checkRequest() {
''' + check + r'''
    return tempMemContext;
}
bool checkIdle(bool differentMenu) {
    ''' + low + r'''
        return true;
    return false;
}
int main() {
    assert(NiVertexColorProperty_GetType() == 10);
    for (unsigned mask = 0; mask < 1024; ++mask) {
        int top = 0;
        bool gap = false;
        for (int i = 0; i < 10; ++i) {
            int id = (mask & (1u << i)) ? 1001 + i : 0;
            manager.auiMenuStack[i] = id;
            if (!id) gap = true;
            if (!gap) top = id;
        }
        for (unsigned state = 0; state < 4; ++state) {
            present = (state & 1) != 0;
            manager.bStateFlag0 = (state & 2) != 0;
            assert(Interface_GetTopMenuID() == (state == 3 ? top : 0));
            for (int i = 0; i < 10; ++i)
                assert(Interface_GetMenuID(i) == (state == 3 ? int(manager.auiMenuStack[i]) : 0));
        }
    }
    assert(!TESMain_GetOpenConsole());
    for (unsigned i = 0; i < 256; ++i) {
        console.cVisible = static_cast<char>(i);
        const bool visible = i > 0 && i < 128;
        assert(console.IsConsoleActive() == visible);
        TESMain_SetOpenConsole(static_cast<unsigned char>(i));
        assert(TESMain_GetOpenConsole() == i);
        assert(checkRequest() == (i != 0 && !visible));
        assert(!TESMain_GetOpenConsole() && !checkRequest());
        TESMain_SetOpenConsole(static_cast<unsigned char>(i));
        consumeRequest();
        consumeRequest();
        assert(requests == int(i));
    }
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
            print(f'Win32 /{opt}: 4,096 stack states, 1,024 UI cases and 256 console bytes passed')


if __name__ == '__main__':
    run()
