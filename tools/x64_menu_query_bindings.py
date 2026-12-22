"""Unify the native loading-menu query with the recovered Interface static method."""

OWNER = 'src/fallout/interface/interface.cpp'
PROVIDER = (
    '// @fnv 0x00705e80\n'
    'bool InterfaceInterfaceView::IsGamePaused()\n'
    '{\n'
    '    return Menu::IsMenuVisible(static_cast<Interface::enumMenus>(eLoadingMenu));\n'
    '}\n'
)

# Each approved scope has one original, no-argument call returning AL.
# 1139-teswater already names the shared Interface method and needs no rewrite.
CALLS = {
    'src/fallout/audio/falloutradio.cpp': (
        '00832ad0', 'FalloutradioInterfaceView::IsGamePaused()',
        '    if (g_timeGlobal.GetTimeStamp() - DAT_011dd424 > ::g_011dd5cc.GetUInt() && '
        '!FalloutradioInterfaceView::IsGamePaused())\n',
    ),
    'src/fallout/misc/main.cpp': (
        '00875fd0', 'FUN_00705e80()',
        '    if (!Interface_IsInPipboyMenu() && !Interface_IsInMenuMode() && !FUN_00705e80() && '
        '!g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading() &&\n',
    ),
    'src/fallout_shared/tes.cpp': (
        '00457d70', 'FUN_00705e80()',
        '        if (FUN_00705e80() && !LoadingMenu_GetResetFlagged())\n',
    ),
    'src/fallout_shared/tesobjectcell.cpp': (
        '00548880', 'FUN_00705e80()',
        '                if (FUN_00705e80() || ((FNV_SaveLoad*)DAT_011ddf38)->BGSSaveLoadGame_GetSaveGameLoading())\n',
    ),
    'src/fallout_shared/tessaveloadgame.cpp': (
        '00861ea0', 'TessaveloadgameInterfaceView::IsGamePaused()',
        '        if (!TessaveloadgameInterfaceView::IsGamePaused())\n',
    ),
}


def port_loading_menu_query(source, relative):
    if relative == OWNER:
        if source.count(PROVIDER) != 1 or source.count('// @fnv 0x00705e80\n') != 1:
            raise ValueError('interface: expected exactly one native loading-menu query provider')
        # Move the existing body, not the lookup or its historical 0x3EF menu ID.
        provider = PROVIDER.replace('bool InterfaceInterfaceView::', 'bool Interface::').replace(
            '(eLoadingMenu)', '(InterfaceInterfaceView::eLoadingMenu)')
        return source.replace(PROVIDER, provider, 1)

    site = CALLS.get(relative)
    if site is None:
        return source
    address, old, call = site
    marker = f'\n// @fnv 0x{address}\n'
    if source.count(marker) != 1 or source.count(call) != 1:
        raise ValueError(f'{relative}: expected one loading-menu guard in 0x{address}')
    begin = source.index(marker) + len(marker)
    end = source.find('\n// @fnv ', begin)
    if end < 0:
        end = len(source)
    scope = source[begin:end]
    if scope.count(call) != 1 or scope.count(old) != 1:
        raise ValueError(f'{relative}: loading-menu call escaped recovered body 0x{address}')
    change = scope.replace(call, call.replace(old, '::Interface::IsGamePaused()'), 1)
    depth = '../../..' if relative.startswith('src/fallout/') else '../..'
    return f'#include "{depth}/include/Interface.h"\n' + source[:begin] + change + source[end:]
