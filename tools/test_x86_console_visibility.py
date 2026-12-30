"""Exercise Win32 console construction, publication and visibility without starting the game."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_console_visible import UI


def run():
    cpp = source(UI + 'menuconsole.cpp')
    header = source(UI + 'menuconsole_idle.h')
    start = header.index('class ConsoleManager\n{')
    manager = header[start:header.index('#pragma pack(pop)', start)]
    check('console_visibility', '\n'.join((
        PRELUDE, manager, 'ConsoleManager* ConsoleManager::pInstance;',
        method(cpp, 'ConsoleManager::ConsoleManager()'),
        method(cpp, 'ConsoleManager* ConsoleManager::Instance(bool'),
        method(cpp, 'void ConsoleManager::Init()'),
        method(cpp, 'bool ConsoleManager::IsConsoleActive()'),
        method(cpp, 'bool __cdecl Interface_IsConsoleVisible()'),
        TEST)))


PRELUDE = r"""
#include <cassert>
#include <cstddef>
#include <cstring>
#include <initializer_list>
#include "fnv_win32_console_visible.h"
struct InterfaceManager { bool bStateFlag0; } ui, *current;
int gets, fonts, compilers;
InterfaceManager* InterfaceManager_GetSingleton() { ++gets; return current; }
struct ScriptCompiler { ScriptCompiler() { ++compilers; } };
struct NiTList_BSStringT_char___ { void *head, *tail; unsigned count; };
struct Value { int i; Value* Int() { return this; } };
Value DAT_011d8d38{5}, g_011d8d44{-7}, g_011d8d08{927};
struct FontManager {
    static FontManager* Instance() { static FontManager self; return &self; }
    FontManager* GetFont(int n) { assert(n == 4); ++fonts; return this; }
    float GetHeight() { return 15.75f; }
};
"""

TEST = r"""
int main()
{
    static_assert(sizeof(ConsoleManager) == 0x914);
    assert(!Interface_IsConsoleVisible() && gets == 1);
    current = &ui;
    assert(!Interface_IsConsoleVisible() && gets == 3);
    ui.bStateFlag0 = true;
    assert(!Interface_IsConsoleVisible() && !ConsoleManager::Instance(false));
    assert(!fonts && !compilers);

    ConsoleManager* console = ConsoleManager::Instance(true);
    assert(console && console == ConsoleManager::Instance(false));
    assert(console->m_pScriptCompiler && !console->bIsActive && !console->cVisible);
    for (auto list : {&console->m_kOutputLines, &console->m_kCommandHistory})
        assert(!list->head && !list->tail && !list->count);
    assert(!console->m_iCommandHistoryPosition && !console->m_iOutputLineCount);
    assert(console->iConsoleLineSpacing == 18);
    assert(console->m_iConsoleX == -7 && console->m_iConsoleY == 927);
    assert(!console->m_bRecordingBatch && !console->m_iBatchCommandCount);
    for (char c : console->m_acOutputFilename) assert(!c);
    for (int i = 0; i < 256; ++i)
    {
        console->cVisible = (char)i;
        console->bIsActive = !i;
        assert(Interface_IsConsoleVisible() == (i > 0 && i < 128));
        assert(console->cVisible == (char)i && console->bIsActive == !i);
    }
    console->cVisible = 1;
    ui.bStateFlag0 = false;
    assert(!Interface_IsConsoleVisible());
    current = nullptr;
    assert(!Interface_IsConsoleVisible());
    assert(compilers == 1 && fonts == 1);
    delete console->m_pScriptCompiler;
    delete console;
}
"""


if __name__ == '__main__':
    run()
