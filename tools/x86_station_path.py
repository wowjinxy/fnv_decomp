"""The two station searches build the same PathingPath as the map and player."""
from x86_doors import block, edit


def station_path(text, path):
    if path != 'src/fallout_shared/bgstalkingactivator.cpp':
        return text
    text = block(text, '// PathingPath with its real members', '#ifndef _WIN64',
                 '#include "fnv_win32_station_path.inl"\n\n')
    return edit(text, 'RadioPathingPath', 'PathingPath', 3)
