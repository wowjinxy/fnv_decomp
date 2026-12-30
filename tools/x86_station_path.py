"""The two station searches build the same PathingPath as the map and player."""
from x86_doors import block, edit


def station_path(text, path):
    if path == 'src/fallout_shared/pathfinding/teleportpath.cpp':
        return block(text, 'struct FUN_006f4990_shell : public PathingPath', 'struct Elem16\n',
                     '#include "fnv_win32_path_clear.inl"\n\n')
    if path == 'src/fallout_shared/pathfinding/pathfind.cpp':
        text = block(text, 'struct FUN_006f4990_shell\n', 'struct Arr_006cee30\n', '')
        return edit(text, '((FUN_006f4990_shell*)apRetPath)->TeleportPath_Clear();',
                    'static_cast<PathingPath*>(apRetPath)->TeleportPath_Clear();')
    if path == 'src/staging/blk_00940000_od.cpp':
        text = block(text, 'struct FUN_00952f90_member\n', 'class FUN_00952f90_cls\n',
                     '#include "PathingPath.h"\n\n')
        text = edit(text, 'FUN_00952f90_member m_6f8;', 'PathingPath m_6f8;')
        return edit(text, '// Calls v10(1) on m_6f4 if non-null,',
                    'static_assert(offsetof(FUN_00952f90_cls, m_6f8) == 0x6F8);\n'
                    '// Calls v10(1) on m_6f4 if non-null,')
    if path != 'src/fallout_shared/bgstalkingactivator.cpp':
        return text
    text = block(text, '// PathingPath with its real members', '#ifndef _WIN64',
                 '#include "fnv_win32_station_path.inl"\n\n')
    return edit(text, 'RadioPathingPath', 'PathingPath', 3)
