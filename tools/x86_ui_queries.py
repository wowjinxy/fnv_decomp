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


TOP_CLIENTS = {
    'src/bsmenu/menu.cpp': 'int ',
    'src/fallout/interface/interfacemanager.cpp': 'int __cdecl ',
    'src/fallout/interface/menus/hudmainmenu.cpp': 'int __cdecl ',
    'src/fallout/interface/menus/hudmainmenu_ctx2_variant.cpp': 'extern int ',
    'src/fallout/interface/menus/inventorymenu.cpp': 'int __cdecl ',
    'src/fallout/interface/menus/messagemenu.cpp': 'int __cdecl ',
    'src/fallout/interface/menus/quantitymenu.cpp': 'int ',
    'src/fallout/misc/main.cpp': 'int __cdecl ',
    'src/fallout_shared/tessaveloadgame.cpp': 'int __cdecl ',
}


def menu_stack(text, path):
    if path == 'src/fallout/interface/interface.cpp':
        for addr in ('007023c0', '00702400'):
            text = block(text, 'namespace fnv_' + addr + ' {', '// @fnv 0x' + addr, '')
            text = edit(text, '}  // namespace fnv_' + addr + '\n', '')
        text = edit(text, 'reinterpret_cast<Modifier*>(InterfaceManager_GetSingleton())->GetMenuStackEntry(aiIndex)',
                    'InterfaceManager_GetSingleton()->GetMenuStackEntry(aiIndex)')
        text = edit(text, 'return reinterpret_cast<InterfaceManager*>(InterfaceManager_GetSingleton())->GetTopEnterStackEntry();',
                    'return InterfaceManager_GetSingleton()->GetTopEnterStackEntry();')
    elif path in TOP_CLIENTS:
        text = edit(text, TOP_CLIENTS[path] + 'Interface_GetTopMenuID();\n', '')
        if path == 'src/bsmenu/menu.cpp':
            text = edit(text, 'using fnv_00a1c520::Interface_GetTopMenuID;\n', '')
        elif path == 'src/fallout/interface/interfacemanager.cpp':
            text += '''
// 00714F00 scans up to ten entries. 00714F70 reads the indexed slot directly.
static_assert(offsetof(InterfaceManager, auiMenuStack) == 0x114);
static_assert(sizeof(InterfaceManager::auiMenuStack) == 10 * 4);
'''
    elif path == 'src/fallout/misc/saveload/bgssaveloadmanager.cpp':
        text = edit(text, 'int Interface_GetMenuID(unsigned int);\n', '')
        # 00851052 -> 00702440 returns ten; the unsigned index stays in 0..9.
        text = edit(text, 'Interface_GetMenuID(index)', 'Interface_GetMenuID(static_cast<int>(index))')
    else:
        return text
    return '#include "fnv_win32_menu_stack.h"\n' + text


def ui_queries(text, path):
    text = menu_stack(text, path)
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
