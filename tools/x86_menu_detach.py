"""One Win32 menu teardown flag, including the otherwise private fader copy."""
from x86_doors import edit

UI = 'src/fallout/interface/'
MAIN = 'src/fallout/misc/main.cpp'
HEADER = '#include "fnv_win32_menu_detach.h"\n'
# (declaration, count, uses). Each list-box specialization checks both
# its linked entries and the embedded first entry at 011D8909.
BYTE = 'extern unsigned char DAT_011d8909;'
BOOL = 'extern bool DAT_011d8909;'
PLAIN = 'extern bool s_bAllowDetach;'
PREFIXED = 'extern bool _s_bAllowDetach;'
C_LINK = 'extern "C" bool s_bAllowDetach;'
USES = {
    MAIN: [(C_LINK, 1, 2)],
    UI + 'interfacemanager.cpp': [(BYTE, 1, 2)],
    UI + 'listbox.cpp': [(BOOL, 3, 20), (PREFIXED, 1, 2), (C_LINK, 1, 2)],
    UI + 'listbox_h_unit.cpp': [(C_LINK, 1, 2), ('extern bool s_bAllowDetachX;', 1, 2), (BYTE, 1, 2)],
    UI + 'menus/computersmenu.cpp': [(PLAIN, 1, 2)],
    UI + 'menus/levelupmenu.cpp': [(PLAIN, 1, 2)],
    UI + 'menus/recipemenu.cpp': [(BYTE, 1, 2), (PREFIXED, 1, 2), ('extern unsigned char s_bAllowDetach;', 1, 2)],
    'src/fallout/ai/processlists.cpp': [(PREFIXED, 1, 1)],
}


def menu_detach(text, path):
    if path == UI + 'fadermanager_object_decls.h':
        return edit(text, 'static bool s_bAllowDetach;\n', '')
    if path == UI + 'fadermanager.cpp':
        return HEADER + edit(text, 'if (abForce || s_bAllowDetach)', 'if (abForce || ::FnvInterface::allowDetach)')
    if path not in USES:
        return text
    for declaration, count, uses in USES[path]:
        text = edit(text, declaration + '\n', '', count)
        name = declaration.split()[-1][:-1]
        if path in (MAIN, UI + 'interfacemanager.cpp'):
            text = edit(text, name + ' = ', '::FnvInterface::allowDetach = ', uses)
        else:
            text = edit(text, name + ')', '::FnvInterface::allowDetach)', uses)
    if path == MAIN:
        text = 'bool FnvInterface::allowDetach = false;\n' + text
    return HEADER + text
