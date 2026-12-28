"""Use the same Win32 media storage in the loader, menus and audio workers."""
import re
from x86_doors import block, edit

MEDIA = 'src/fallout/audio/falloutaudiomedia.cpp'
DECLS = 'src/fallout/audio/falloutaudiomedia_decls.h'
START = 'src/fallout/interface/menus/startmenu.cpp'
WORKER = 'src/staging/blk_00820000_od.cpp'
COUNTS = {
    MEDIA: 22, DECLS: 17, START: 31, WORKER: 31,
    'src/staging/blk_00820000_od_decl_variant.cpp': 31,
    'src/fallout/audio/falloutradio.cpp': 1,
    'src/fallout/interface/menus/loadingmenu.cpp': 2,
}
SLOT = re.compile(r'(?m)^extern (?:char|unsigned char|int|unsigned int|unsigned long|float) '
                  r'DAT_011dd(?:0f0|1f8|30[048c]|31[012348c]|3[2-5][048c]|36[048c])(?:\[(?:260)?\])?;\n')
COPY = '''class TaskQueueInterface
{
  public:
    static void __cdecl CopyStringToBuffer(char*, unsigned int, char const*);
};
'''


def media_state(text, path):
    if path not in COUNTS:
        return text
    text, count = SLOT.subn('', text)
    if count != COUNTS[path]:
        raise ValueError(f'{path}: expected {COUNTS[path]} media declarations, found {count}')
    if path == START:
        for name in ('DAT_011dd0f0', 'DAT_011dd1f8'):
            text = edit(text, '&' + name + ', 0x104,', name + ', sizeof(' + name + '),')
    if path == MEDIA:
        text = block(text, 'namespace fnv_008300c0 {\nstruct TaskQueueInterface\n', 'void _FNV_Warning(char const*, ...);',
                     'namespace fnv_008300c0 {\n')
        return '#include "fnv_win32_media_state.inl"\n' + COPY + text
    if path == WORKER:
        text = edit(text, 'void __cdecl AudStrCpy(char* dst, unsigned int size, const char* src);\n', '')
        text = COPY + edit(text, 'AudStrCpy(', 'TaskQueueInterface::CopyStringToBuffer(', 4)
    return '#include "fnv_win32_media_state.h"\n' + text
