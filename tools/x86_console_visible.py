"""Bind the verified 00703D50 calls to the UI query, not to the member at 004A4020."""
from x86_doors import block, edit

UI = 'src/fallout/interface/'
MENU = UI + 'menus/'
INCLUDE = '#include "fnv_win32_console_visible.h"\n'
QUERY = '::Interface_IsConsoleVisible()'

# Remove the local declarations; notably, the debug-text caller only consumes AL.
DIRECT = {
    'src/bsmenu/debugtext_ob1_variant.cpp': ('unsigned char __cdecl ', 1),
    MENU + 'bartermenu.cpp': ('bool __cdecl ', 1),
    MENU + 'hudmainmenu.cpp': ('bool ', 1),
    MENU + 'sleepwaitmenu.cpp': ('bool __cdecl ', 1),
    MENU + 'startmenu.cpp': ('extern bool __cdecl ', 1),
    'src/fallout/misc/main.cpp': ('bool __cdecl ', 2),
    'src/fallout_shared/tesscriptfunctions.cpp': ('bool ', 1),
}
LOCAL = {
    UI + 'fopipboymanager.cpp': ('bool __cdecl IsConsoleActive();', 'if (IsConsoleActive()', 'if (' + QUERY, 1),
    UI + 'interfacemanager.cpp': ('    static bool IsConsoleActive();', 'IFH::IsConsoleActive()', QUERY, 2),
    MENU + 'dialogmenu.cpp': (None, 'DialogMenuInterfaceCalls::IsConsoleActive()', QUERY, 1),
    MENU + 'vatsmenu.cpp': ('bool xFUN_00703d50();', 'xFUN_00703d50()', QUERY, 1),
    'src/fallout/misc/main.cpp': ('    static bool IsConsoleActive();', 'MainInterfaceView::IsConsoleActive()', QUERY, 1),
    'src/fallout/misc/saveload/bgssaveloadmanager.cpp':
        ('    bool IsConsoleActive();', 'SaveLoadInterface::IsConsoleActive()', QUERY, 1),
    'src/gamebryo2.2/corelibs/nimain/niparallelupdatetaskmanager.cpp':
        (None, 'Interface::IsConsoleActive()', QUERY, 2),
}

VISIBLE = """
// @fnv 0x00703d50
bool __cdecl Interface_IsConsoleVisible()
{
    if (InterfaceManager_GetSingleton() && InterfaceManager_GetSingleton()->bStateFlag0 &&
        ConsoleManager::Instance(false))
        return ConsoleManager::Instance(true)->IsConsoleActive();
    return false;
}
"""

CTOR = """// @fnv 0x0071af10
ConsoleManager::ConsoleManager() : m_kOutputLines{}, m_kCommandHistory{}
{
    bIsActive = false;
    m_pScriptCompiler = nullptr;
    m_iOutputLineCount = 0;
    cVisible = 0;
    m_iCommandHistoryPosition = 0;
    iConsoleLineSpacing = (int)FontManager::Instance()->GetFont(DAT_011d8d38.Int()->i - 1)->GetHeight() + 3;
    m_iConsoleX = g_011d8d44.Int()->i;
    m_iConsoleY = g_011d8d08.Int()->i;
    m_bRecordingBatch = false;
    m_iBatchCommandCount = 0;
    memset(m_acOutputFilename, 0, sizeof(m_acOutputFilename));
}
static_assert(sizeof(ConsoleManager) == 0x914);
static_assert(offsetof(ConsoleManager, m_kOutputLines) == 4);
static_assert(offsetof(ConsoleManager, m_kCommandHistory) == 0x10);
static_assert(offsetof(ConsoleManager, iConsoleLineSpacing) == 0x2C);
static_assert(offsetof(ConsoleManager, m_acOutputFilename) == 0x810);

"""


def console_visible(text, path):
    if path == UI + 'interface.cpp':
        # Emit next to the concrete manager. Leave the adjacent toggle and menu queries intact.
        return block(text, 'namespace fnv_00703d50 {', 'namespace fnv_00703da0 {', '')
    if path == UI + 'menuconsole.cpp':
        text = block(text, 'class GlobalObject_0048f200\n', 'struct FUN_0071d750_shell\n', CTOR)
        return INCLUDE + text + VISIBLE
    if path not in DIRECT and path not in LOCAL:
        return text
    if path in DIRECT:
        decl, count = DIRECT[path]
        text = edit(text, decl + 'Interface_IsConsoleVisible();\n', '')
        text = edit(text, 'Interface_IsConsoleVisible()', QUERY, count)
    if path in LOCAL:
        decl, old, new, count = LOCAL[path]
        if decl:
            text = edit(text, decl + '\n', '')
        text = edit(text, old, new, count)
    return INCLUDE + text
