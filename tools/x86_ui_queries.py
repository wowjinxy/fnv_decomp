"""Connect live UI queries, retaining the byte and dword mode checks."""
from x86_doors import block, edit


DIALOG_CLIENTS = {
    'src/fallout/ai/actor.cpp': '',
    'src/fallout/interface/menus/messagemenu.cpp': '',
    'src/fallout/interface/menus/startmenu.cpp': '',
    'src/fallout_shared/tes.cpp': '',
    'src/staging/blk_00920000_od.cpp': 'extern "C" ',
    'src/tesreputation.cpp': 'cdecl',
}


def ui_queries(text, path):
    if path == 'src/fallout/interface/interfacemanager.cpp':
        text = edit(text, 'bool TESMain_GetOpenConsole();\n', '')
        text = edit(text, 'void TESMain_SetOpenConsole(int);\n', '')
        text = edit(text, 'extern unsigned char DAT_011dea2f;\n', '', 2)
        text = edit(text, 'DAT_011dea2f', 's_consoleRequest', 2)
        return ('#include "fnv_win32_console_request.h"\n'
                'static unsigned char s_consoleRequest = 0; // 011DEA2F\n' + text)
    if path == 'src/fallout/interface/menuconsole_idle.h':
        return edit(text, '    bool Idle(int);', '    bool IsConsoleActive();\n    bool Idle(int);')
    if path == 'src/fallout/interface/menuconsole.cpp':
        return text + '''
// 004A4020: signed positive, not bIsActive or the older m_bVisible.
static_assert(sizeof(ConsoleManager) == 0x914);
static_assert(offsetof(ConsoleManager, cVisible) == 0x38);
bool ConsoleManager::IsConsoleActive()
{
    return static_cast<signed char>(cVisible) > 0;
}
'''
    if path == 'src/fallout_shared/bgsdecalmanager.cpp':
        # Move the detached 004A4020 read to the real console layout above.
        return block(text, 'struct NiSourceTexture;\nstruct ScriptCompiler;\nstruct ConsoleManager\n',
                     '// @fnv 0x004b4660', '')
    if path == 'src/fallout/interface/interface.cpp':
        # 00705100: live flag set at 00761833, cleared at 00761996 and 00762297.
        text = edit(text, 'extern bool DAT_011d9514;', 'bool DAT_011d9514 = false;')
        text = block(text, 'namespace fnv_007050d0 {', '// @fnv 0x007050d0', '')
        text = edit(text, '}  // namespace fnv_007050d0\n', '')
        text = edit(text, 'return *(int*)((char*)InterfaceManager_GetSingleton() + 0x4bc) == 2;',
                    'return InterfaceManager_GetSingleton()->uiPipboyMode == 2;')
        text += '\nstatic_assert(offsetof(InterfaceManager, uiPipboyMode) == 0x4bc);\n'
    elif path == 'src/staging/blk_00760000_od.cpp':
        text = edit(text, 'extern bool DAT_011d9514;\n', '')
        return 'extern bool DAT_011d9514;\n' + edit(text, '    DAT_011d9514 = true;', '    ::DAT_011d9514 = true;')
    elif path in DIALOG_CLIENTS:
        prefix = DIALOG_CLIENTS[path]
        decl = 'bool __cdecl ' if prefix == 'cdecl' else prefix + 'bool '
        text = edit(text, decl + 'Interface_InDialog();\n', '')
        if path.endswith('/messagemenu.cpp'):
            text = edit(text, 'unsigned char __cdecl Interface_InDialog();\n', '')
        elif path.endswith('/blk_00920000_od.cpp'):
            # 0093E860 uses the same queries as the frame update.
            text = edit(text, 'extern "C" bool Interface_IsInMenuMode();\n', '')
            text = edit(text, 'extern "C" bool Interface_IsPipboyOpening();\n', '')
    elif path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'bool __cdecl TESMain_GetOpenConsole();\n', '')
        text = edit(text, 'void __cdecl TESMain_SetOpenConsole(int);\n', '')
        text = '#include "fnv_win32_console_request.h"\n' + text
        text = edit(text, 'extern bool __cdecl Interface_IsInMenuMode();\n', '', 2)
        text = edit(text, 'bool __cdecl Interface_IsInMenuMode();\n', '', 2)
        text = edit(text, 'bool __cdecl Interface_IsPipboyOpening();\n', '', 2)
        text = edit(text, 'bool Interface_IsPipboyOpening();\n', '')
        text = edit(text, 'bool __cdecl Interface_InDialog();\n', '')
        text = edit(text, '    signed char InterfaceManager_GetMenuMode();\n', '')
        text = edit(text, 'Service* __cdecl InterfaceManager_GetSingleton();\n', '')
        # 0086E743 calls 00424940, not 007023A0: use only the low byte.
        text = edit(text, 'InterfaceManager_GetSingleton()->InterfaceManager_GetMenuMode() == 3',
                    'static_cast<signed char>(::InterfaceManager_GetSingleton()->uiCurrentMode) == 3')
        text = 'class InterfaceManager;\nInterfaceManager* __cdecl InterfaceManager_GetSingleton();\n' + text
        text += '\nstatic_assert(offsetof(InterfaceManager, uiCurrentMode) == 0xc);\n'
    else:
        return text
    return '#include "fnv_win32_ui_queries.h"\n' + text
