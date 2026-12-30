"""Win32 loading-menu presence: one test of the menu pointer, not a UI mode."""
from x86_doors import edit
from x86_rendered_selection import FRAME, INTERFACE, UI

SCRIPT = 'src/fallout_shared/tesscriptfunctions.cpp'
SAVE = 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'
SKY = 'src/fallout_shared/sky/sky.cpp'
QUERY = 'FnvStartup::IsLoadingMenuEnabled()'
HEADER = '#include "fnv_loading_menu_state.h"\n'


def loading_query(s, path):
    if path == UI:
        s = edit(s, '    static bool IsInterfaceActive();\n', '')
        return edit(s, 'bool InterfaceInterfaceView::IsInterfaceActive()',
                    'bool __cdecl ' + QUERY)
    if path == INTERFACE:
        s = edit(s, 'struct LoadingMenuHelper\n{\n    static bool IsInterfaceActive();\n};\n', '')
        s = edit(s, 'struct Interface_Helper\n{\n    static bool __cdecl IsInterfaceActive();\n};\n', '')
        s = edit(s, '    static bool IsInterfaceActive();\n', '')
        s = edit(s, 'bool __cdecl IsInterfaceActive();\n', '')
        for owner, count in (('IFH::', 1), ('LoadingMenuHelper::', 1), ('Interface_Helper::', 3), ('', 2)):
            s = edit(s, owner + 'IsInterfaceActive()', QUERY, count)
        return s
    if path == SAVE:
        s = edit(s, '    bool IsInterfaceActive();\n', '')
        return HEADER + edit(s, 'SaveLoadInterface::IsInterfaceActive()', QUERY, 3)
    if path == SKY:
        # SkySound_Play resides in the native audio include.
        return edit(s, 'bool FUN_00705ea0();\n', '')
    if path == SCRIPT:
        s = edit(s, 'unsigned char FUN_00705ea0();\n', '')
        return HEADER + edit(s, '(FUN_00705ea0() != 0)', QUERY)
    if path == 'src/fallout/interface/fopipboymanager.cpp':
        s = edit(s, 'bool FUN_00705ea0();\n', '')
        return HEADER + edit(s, 'FUN_00705ea0()', QUERY, 2)  # comment and destructor
    if path in (FRAME, 'src/staging/blk_00700000_od.cpp'):
        s = edit(s, 'bool __cdecl FUN_00705ea0();\n', '')
        return ('' if path == FRAME else HEADER) + edit(s, 'FUN_00705ea0()', QUERY)
    return s
